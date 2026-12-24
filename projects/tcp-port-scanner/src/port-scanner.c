#define _POSIX_C_SOURCE 200809L

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <getopt.h>
#include <limits.h>
#include <netdb.h>
#include <poll.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

struct target {
    struct sockaddr_storage address;
    socklen_t length;
    uint32_t first, last; /* Inclusive IPv4 range, in host byte order. */
    int range;
};

struct targets {
    struct target *items;
    size_t count;
};

struct iterator {
    const struct targets *targets;
    const uint16_t *ports;
    size_t port_count, target_index, port_index;
    uint64_t offset;
};

struct connection {
    struct sockaddr_storage address;
    int64_t deadline;
};

static void usage(FILE *out)
{
    fprintf(out,
        "Usage: port-scanner [OPTIONS] -t <targets> -p <ports>\n"
        "Probe TCP ports and print one line per open port.\n\n"
        "  -t, --targets SPEC  IP, hostname, or inclusive IPv4 range\n"
        "                      (comma-separated lists and repeated -t allowed)\n"
        "  -p, --ports SPEC    Port or inclusive range, e.g. 22,80,8000-8010\n"
        "                      (repeated -p allowed; ports 1-65535)\n"
        "  -j, --jobs N        Maximum simultaneous connections (default: 64, max: 4096)\n"
        "  -w, --timeout MS    Timeout per connection in milliseconds (default: 500)\n"
        "  -h, --help          Show this help\n\n"
        "Examples:\n"
        "  ./port-scanner -t 127.0.0.1 -p 1-1024\n"
        "  ./port-scanner -t 192.168.1.1-192.168.1.10,localhost -p 22,80,443 -j 32 -w 200\n"
        "Output: 192.168.1.42:22 open (IPv6: [::1]:22 open)\n");
}

static void fail(const char *message)
{
    fprintf(stderr, "port-scanner: %s\n", message);
    exit(EXIT_FAILURE);
}

static unsigned long number(const char *text, unsigned long maximum)
{
    unsigned long result;
    char *end;
    const char *p;
    if (!*text)
        fail("expected a positive integer");
    for (p = text; *p; ++p)
        if (*p < '0' || *p > '9')
            fail("expected a positive integer");
    errno = 0;
    result = strtoul(text, &end, 10);
    if (errno || *end || result == 0 || result > maximum)
        fail("number is outside the allowed range (see --help)");
    return result;
}

static char *copy_spec(const char *spec)
{
    char *copy;
    size_t length = strlen(spec);
    if (!length || spec[0] == ',' || spec[length - 1] == ',' || strstr(spec, ",,"))
        fail("empty item in specification");
    copy = strdup(spec);
    if (!copy)
        fail("out of memory");
    return copy;
}

static void add_target(struct targets *targets, const struct target *target)
{
    struct target *items = realloc(targets->items,
                                  (targets->count + 1) * sizeof(*items));
    if (!items)
        fail("out of memory");
    targets->items = items;
    targets->items[targets->count++] = *target;
}

static int same_address(const struct target *left, const struct target *right)
{
    if (left->address.ss_family != right->address.ss_family)
        return 0;
    if (left->address.ss_family == AF_INET) {
        const struct sockaddr_in *a = (const struct sockaddr_in *)&left->address;
        const struct sockaddr_in *b = (const struct sockaddr_in *)&right->address;
        return a->sin_addr.s_addr == b->sin_addr.s_addr;
    } else {
        const struct sockaddr_in6 *a = (const struct sockaddr_in6 *)&left->address;
        const struct sockaddr_in6 *b = (const struct sockaddr_in6 *)&right->address;
        return a->sin6_scope_id == b->sin6_scope_id &&
               memcmp(&a->sin6_addr, &b->sin6_addr, sizeof(a->sin6_addr)) == 0;
    }
}

static void parse_targets(struct targets *targets, const char *spec)
{
    char *copy = copy_spec(spec), *save, *item;
    for (item = strtok_r(copy, ",", &save); item;
         item = strtok_r(NULL, ",", &save)) {
        struct target target = {0};
        char *dash = strchr(item, '-');
        struct addrinfo hints = {0}, *results, *result;
        size_t first_result = targets->count;
        int status;
        if (dash) {
            struct in_addr first, last;
            int valid_first, valid_last;
            *dash = '\0';
            valid_first = inet_pton(AF_INET, item, &first) == 1;
            valid_last = inet_pton(AF_INET, dash + 1, &last) == 1;
            *dash = '-';
            if (valid_first || valid_last) {
                if (!valid_first || !valid_last)
                    fail("IPv4 ranges require two full IPv4 addresses");
                target.first = ntohl(first.s_addr);
                target.last = ntohl(last.s_addr);
                if (target.first > target.last)
                    fail("target range starts after its end");
                target.range = 1;
                target.length = sizeof(struct sockaddr_in);
                target.address.ss_family = AF_INET;
                add_target(targets, &target);
                continue;
            }
        }
        hints.ai_family = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;
        status = getaddrinfo(item, NULL, &hints, &results);
        if (status) {
            fprintf(stderr, "port-scanner: cannot resolve '%s': %s\n",
                    item, gai_strerror(status));
            exit(EXIT_FAILURE);
        }
        for (result = results; result; result = result->ai_next) {
            size_t i;
            if (result->ai_family != AF_INET && result->ai_family != AF_INET6)
                continue;
            memset(&target, 0, sizeof(target));
            memcpy(&target.address, result->ai_addr, result->ai_addrlen);
            target.length = (socklen_t)result->ai_addrlen;
            /* Some server hosts files contain repeated entries for a name. */
            for (i = first_result; i < targets->count; ++i)
                if (same_address(&targets->items[i], &target))
                    break;
            if (i == targets->count)
                add_target(targets, &target);
        }
        freeaddrinfo(results);
    }
    free(copy);
}

static void parse_ports(unsigned char *selected, const char *spec)
{
    char *copy = copy_spec(spec), *save, *item;
    for (item = strtok_r(copy, ",", &save); item;
         item = strtok_r(NULL, ",", &save)) {
        char *dash = strchr(item, '-');
        unsigned long first, last, port;
        if (dash)
            *dash = '\0';
        first = number(item, 65535);
        last = dash ? number(dash + 1, 65535) : first;
        if (first > last)
            fail("port range starts after its end");
        for (port = first; port <= last; ++port)
            selected[port] = 1;
    }
    free(copy);
}

/* Generate attempts lazily so even a large IP range takes constant space. */
static int next_attempt(struct iterator *iterator,
                        struct sockaddr_storage *address, socklen_t *length)
{
    const struct target *target;
    uint16_t port;
    if (iterator->target_index == iterator->targets->count)
        return 0;
    target = &iterator->targets->items[iterator->target_index];
    *address = target->address;
    *length = target->length;
    port = htons(iterator->ports[iterator->port_index]);
    if (address->ss_family == AF_INET) {
        struct sockaddr_in *ipv4 = (struct sockaddr_in *)address;
        ipv4->sin_port = port;
        if (target->range)
            ipv4->sin_addr.s_addr = htonl(target->first + (uint32_t)iterator->offset);
    } else {
        ((struct sockaddr_in6 *)address)->sin6_port = port;
    }
    if (++iterator->port_index == iterator->port_count) {
        iterator->port_index = 0;
        if (!target->range || ++iterator->offset > (uint64_t)target->last - target->first) {
            iterator->offset = 0;
            ++iterator->target_index;
        }
    }
    return 1;
}

static int64_t milliseconds(void)
{
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) < 0)
        fail("cannot read monotonic clock");
    return (int64_t)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

static void report_open(const struct sockaddr_storage *address)
{
    char host[INET6_ADDRSTRLEN];
    unsigned int port;
    if (address->ss_family == AF_INET) {
        const struct sockaddr_in *ipv4 = (const struct sockaddr_in *)address;
        if (!inet_ntop(AF_INET, &ipv4->sin_addr, host, sizeof(host)))
            fail("cannot format IPv4 address");
        port = ntohs(ipv4->sin_port);
        if (printf("%s:%u open\n", host, port) < 0)
            fail("cannot write output");
    } else {
        const struct sockaddr_in6 *ipv6 = (const struct sockaddr_in6 *)address;
        if (!inet_ntop(AF_INET6, &ipv6->sin6_addr, host, sizeof(host)))
            fail("cannot format IPv6 address");
        port = ntohs(ipv6->sin6_port);
        if (printf("[%s]:%u open\n", host, port) < 0)
            fail("cannot write output");
    }
}

static void scan(struct iterator *iterator, size_t jobs, int timeout)
{
    struct pollfd *fds = calloc(jobs, sizeof(*fds));
    struct connection *connections = calloc(jobs, sizeof(*connections));
    size_t i, active = 0;
    if (!fds || !connections)
        fail("out of memory");
    for (i = 0; i < jobs; ++i)
        fds[i].fd = -1;
    for (;;) {
        int wait_ms = timeout, status;
        int64_t now;
        for (i = 0; i < jobs; ++i) {
            socklen_t length;
            while (fds[i].fd == -1 &&
                   next_attempt(iterator, &connections[i].address, &length)) {
                int fd = socket(connections[i].address.ss_family, SOCK_STREAM, 0);
                int flags;
                if (fd < 0) {
                    perror("port-scanner: socket (try reducing --jobs)");
                    exit(EXIT_FAILURE);
                }
                flags = fcntl(fd, F_GETFL, 0);
                if (flags < 0 || fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0) {
                    close(fd);
                    fail("cannot make socket nonblocking");
                }
                connections[i].deadline = milliseconds() + timeout;
                status = connect(fd, (struct sockaddr *)&connections[i].address, length);
                if (status == 0)
                    report_open(&connections[i].address);
                else if (errno == EINPROGRESS || errno == EINTR) {
                    fds[i].fd = fd;
                    fds[i].events = POLLOUT;
                    ++active;
                    break;
                } else if (errno == EACCES || errno == EPERM || errno == ENOMEM ||
                           errno == ENOBUFS || errno == EADDRNOTAVAIL) {
                    perror("port-scanner: connect");
                    close(fd);
                    exit(EXIT_FAILURE);
                }
                close(fd);
            }
        }
        if (!active)
            break;
        now = milliseconds();
        for (i = 0; i < jobs; ++i) {
            if (fds[i].fd >= 0) {
                int64_t remaining = connections[i].deadline - now;
                if (remaining < wait_ms)
                    wait_ms = remaining > 0 ? (int)remaining : 0;
            }
        }
        status = poll(fds, (nfds_t)jobs, wait_ms);
        if (status < 0) {
            if (errno == EINTR)
                continue;
            fail("cannot poll connections");
        }
        now = milliseconds();
        for (i = 0; i < jobs; ++i) {
            if (fds[i].fd < 0)
                continue;
            if (fds[i].revents) {
                int error;
                socklen_t length = sizeof(error);
                if (getsockopt(fds[i].fd, SOL_SOCKET, SO_ERROR, &error, &length) < 0)
                    fail("cannot read connection status");
                if (error == 0)
                    report_open(&connections[i].address);
            } else if (now < connections[i].deadline) {
                continue;
            }
            close(fds[i].fd);
            fds[i].fd = -1;
            --active;
        }
    }
    free(connections);
    free(fds);
}

int main(int argc, char **argv)
{
    static const struct option options[] = {
        {"targets", required_argument, NULL, 't'},
        {"ports", required_argument, NULL, 'p'},
        {"jobs", required_argument, NULL, 'j'},
        {"timeout", required_argument, NULL, 'w'},
        {"help", no_argument, NULL, 'h'},
        {NULL, 0, NULL, 0}
    };
    unsigned char selected[65536] = {0};
    uint16_t ports[65535];
    size_t port_count = 0, jobs = 64;
    int option, timeout = 500;
    unsigned int port;
    struct targets targets = {0};
    struct iterator iterator = {0};
    /* Help should also work on hosts without access to the specified targets. */
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h")) {
            usage(stdout);
            return EXIT_SUCCESS;
        }
    }
    while ((option = getopt_long(argc, argv, "t:p:j:w:h", options, NULL)) != -1) {
        switch (option) {
        case 't': parse_targets(&targets, optarg); break;
        case 'p': parse_ports(selected, optarg); break;
        case 'j': jobs = (size_t)number(optarg, 4096); break;
        case 'w': timeout = (int)number(optarg, INT_MAX); break;
        case 'h': usage(stdout); free(targets.items); return EXIT_SUCCESS;
        default: usage(stderr); free(targets.items); return EXIT_FAILURE;
        }
    }
    for (port = 1; port <= 65535; ++port)
        if (selected[port])
            ports[port_count++] = (uint16_t)port;
    if (optind != argc || !targets.count || !port_count) {
        fprintf(stderr, "port-scanner: targets and ports are required; no positional arguments allowed\n");
        usage(stderr);
        free(targets.items);
        return EXIT_FAILURE;
    }
    iterator.targets = &targets;
    iterator.ports = ports;
    iterator.port_count = port_count;
    scan(&iterator, jobs, timeout);
    free(targets.items);
    if (fflush(stdout) == EOF)
        fail("cannot write output");
    return EXIT_SUCCESS;
}
