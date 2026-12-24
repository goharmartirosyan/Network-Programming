# Network Programming Labs

Course projects and experiments covering IPv4 subnetting, TCP sockets, concurrent servers, application protocols, and web publishing.

Start with the **TCP port scanner**, **TCP server models**, or **IPv4 subnet calculator**. Each project has its own README with prerequisites, commands, expected behavior, and limitations.

## Programming projects

| Project | Language | What it demonstrates |
| --- | --- | --- |
| [TCP port scanner](projects/tcp-port-scanner/) | C | Nonblocking connections, `poll()`, IPv4/IPv6, target ranges, configurable concurrency and timeouts |
| [TCP server models](projects/tcp-server-models/) | C | Comparing a process per connection with a single `poll()` event loop; includes a persistent-connection variant |
| [IPv4 subnet calculator](projects/ipv4-subnet-calculator/) | Python | Bitwise subnet calculations and seven reference test cases |
| [Select TCP server](projects/select-tcp-server/) | C | Handling multiple clients with `select()` and a simple XOR byte transformation |
| [TCP and HTTP clients](projects/tcp-http-clients/) | C | Opening a TCP connection, sending a request, and reading a response |
| [RSS and podcast publishing](projects/rss-podcast/) | Python | Building RSS XML, podcast enclosures, stable identifiers, and publishing files |

These are educational programs. The server comparison includes the course-provided `poll()` implementation used in the recorded experiments.

## Supporting labs

| Lab | Included work |
| --- | --- |
| [Routing and TTL](labs/routing-and-ttl/) | Recorded routing, ping, and traceroute observations with written answers |
| [Command-line network tools](labs/network-tools/) | Subnet examples and notes on Netcat and the Finger protocol |
| [IRC protocol](labs/irc/) | A recorded IRC session using a raw TCP client |
| [Tor onion service](labs/tor-onion-service/) | Static page, Tor configuration, screenshots, and written answers |

## Folder structure

```text
Network-Programming-Labs/
├── README.md
├── Makefile                  # Build C projects; run local checks
├── projects/
│   └── <project>/
│       ├── README.md         # Purpose, setup, usage, and limitations
│       ├── Makefile          # Where applicable
│       ├── src/              # Source code
│       ├── tests/            # Where available
│       ├── examples/         # Saved outputs and sample files
│       └── docs/             # Written answers and screenshots
├── labs/                     # Reports and configuration exercises
├── docs/
│   ├── organization.md       # Original-to-current folder mapping
│   └── verification.md       # Checks performed and their scope
└── .archive/                 # Original Git histories, kept locally
```

Folders such as `tests/`, `examples/`, and `docs/` appear only where there is material for them. C executables are built into each project's ignored `build/` directory.

## Build and check

From this directory, using macOS or Linux with a C compiler, Make, and Python 3.9 or newer:

```sh
make           # Build all four C projects
make test      # Subnet reference tests and a scanner test on loopback
make clean     # Remove generated C executables
```

The tests need no course server or Internet connection. The scanner test temporarily opens a local listening socket. Run individual programs using their project READMEs; server examples use separate terminals.

## About the collection

The collection contains project source code, tests, recorded results, and lab reports. See the [organization notes](docs/organization.md) for the folder mapping. Original Git histories are stored locally in `.archive/repositories/`, which is ignored by Git.

Saved transcripts, screenshots, addresses, and feed URLs are historical coursework evidence. They do not indicate that the original services are still running.
