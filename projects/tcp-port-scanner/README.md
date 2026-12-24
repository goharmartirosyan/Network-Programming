# TCP Port Scanner

A C command-line scanner that reports successful TCP connections. It uses nonblocking sockets and `poll()` to probe multiple ports concurrently, with a timeout for each connection.

## Build and run

Requires a C11 compiler, Make, and POSIX sockets on macOS or Linux. From this project directory:

```sh
make
./build/port-scanner --help
./build/port-scanner -t 127.0.0.1 -p 8000-8005 -j 16 -w 200
```

For a local demonstration, start `python3 -m http.server 8000 --bind 127.0.0.1` in a separate terminal, then run the scanner. The output includes:

```text
127.0.0.1:8000 open
```

Use targets you own or have permission to test.

## Options

| Option | Meaning | Default |
| --- | --- | --- |
| `-t`, `--targets` | IP address, hostname, inclusive IPv4 range, or comma-separated list; repeatable | Required |
| `-p`, `--ports` | Port, inclusive range, or comma-separated list; repeatable | Required |
| `-j`, `--jobs` | Maximum simultaneous connection attempts, 1–4096 | 64 |
| `-w`, `--timeout` | Per-connection timeout in milliseconds | 500 |
| `-h`, `--help` | Print usage | — |

Hostnames can resolve to IPv4 and IPv6 addresses. IPv6 results use `[address]:port open`. Only open ports are printed; a successful run with no open ports produces no result lines. Output order depends on connection completion.

## Check

```sh
make test
```

Requires Python 3. The test creates a temporary loopback listener, checks open and closed ports, exercises list/range parsing and concurrency, and checks invalid arguments. It uses no external hosts.

## Files and limits

- [src/port-scanner.c](src/port-scanner.c): argument parsing, address resolution, lazy target iteration, and the connection event loop.
- [tests/test_scanner.py](tests/test_scanner.py): local integration checks.

This is a TCP connect scanner. It does not implement UDP scanning, service detection, or application-level health checks. A connection timeout does not cover hostname resolution.
