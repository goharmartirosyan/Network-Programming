# Multiple TCP Clients with select()

A C client/server exercise using `select()` to receive data from multiple clients in a single process. Clients XOR each outgoing byte with the constant `42`; the server reverses the transformation and prints the result.

The XOR operation demonstrates byte handling. It does not provide secure encryption.

## Build and run

Requires a C11 compiler, Make, and POSIX sockets on macOS or Linux. From this project directory:

```sh
make
```

Terminal A:

```sh
./build/server
```

Terminals B and C:

```sh
./build/client
```

Both programs use **127.0.0.1:12346**. Type a message and press Enter in either client. The server prints the received bytes in hexadecimal and the recovered text. The server logs messages locally; it does not send replies to clients. End client input with Ctrl+D, or stop it with Ctrl+C. Press Ctrl+C in the server terminal to shut down its sockets.

## Files

- [src/server.c](src/server.c): listening socket, client descriptor array, readiness loop, and signal cleanup.
- [src/client.c](src/client.c): input loop and byte transformation.
- [Original testing notes](docs/original-testing-notes.txt): recorded multi-client and Ctrl+C checks from the course.

The exercise uses a fixed port and fixed-size buffers. TCP reads may split or combine writes; there is no message-framing protocol or reliable partial-write loop.
