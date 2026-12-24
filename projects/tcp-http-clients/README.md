# TCP and HTTP Clients

Two introductory C clients showing the socket lifecycle: create a socket, set an IPv4 address and port, connect, send bytes, read a response, and close.

## Build

Requires a C compiler, Make, and POSIX sockets on macOS or Linux. From this project directory:

```sh
make
```

## Local TCP client

In one terminal, start Netcat on port 8080. On macOS and OpenBSD-style Netcat:

```sh
nc -l 127.0.0.1 8080
```

With traditional Netcat, use `nc -l -p 8080`. In another terminal:

```sh
./build/client
```

The client sends `Hello Server` to **127.0.0.1:8080**. Type a reply in the listening terminal and press Enter; the client prints that response and exits. Its outgoing text has no trailing newline.

## HTTP client

[src/client_http.c](src/client_http.c) preserves the course example: it connects to the hardcoded IPv4 address `143.244.212.63` on port 80 and sends an HTTP/1.1 request with `Host: mozz.us` and `Connection: close`.

```sh
./build/client_http
```

It prints bytes until the server closes the connection. The saved address may no longer serve that hostname. For a local experiment, change `SERVER_IP` to `127.0.0.1`, `SERVER_PORT` to `8000`, and the Host header to `localhost`, rebuild, and run against `python3 -m http.server 8000 --bind 127.0.0.1`.

These clients use fixed endpoints and blocking I/O. They do not resolve hostnames, use TLS, follow redirects, parse HTTP responses, or retry partial writes. The basic TCP client reads at most 255 response bytes.
