# TCP Server Models: fork() and poll()

A comparison of two ways to serve multiple TCP clients: create a child process for each connection, or keep all connections in one process and wait for socket readiness.

The forking server creates a process for each connection. The course-provided `poll()` server is included because it was used in the recorded comparison. A third version extends the forking server to keep a connection open.

## Build

Requires a C11 compiler, Make, POSIX sockets, and `fork()` on macOS or Linux. From this project directory:

```sh
make
```

| Executable | Address | Behavior |
| --- | --- | --- |
| `build/server` | `127.0.0.1:23425` | Child reads once, replies, and closes the connection |
| `build/poll_server` | `127.0.0.1:23001` | One process handles up to 16 clients, one read and reply per connection |
| `build/server_optional` | `127.0.0.1:23425` | Child keeps reading and replying until the client disconnects |

Run only one of the two forking variants at a time because they share a port.

## Try the forking server

Terminal A:

```sh
./build/server
```

Terminal B:

```sh
nc 127.0.0.1 23425
```

Type `hello` and press Enter. The reply has the form `child PID received: hello`, where the PID changes between runs. Open two clients and leave one idle to observe that the other can still receive a reply.

For the single-process version, run `./build/poll_server` and connect with `nc 127.0.0.1 23001`. Its replies begin `server PID received:`. Use `./build/server_optional` with port 23425 to send multiple messages on the same connection. Press **Ctrl+C** in the server terminal to stop it.

## Evidence and concepts

- [Process output](examples/process-output.txt) records two child processes for the forking server and a single process for the poll server, plus shutdown output.
- [Written answers](docs/answers.txt) explain descriptor ownership, `SIGCHLD`, `waitpid()`, `EINTR`, and readiness polling.

The parent closes its copy of each accepted socket; the child closes its copy of the listening socket. `SIGCHLD` handling reaps finished children. The poll version tracks connected sockets in an array instead of creating processes.

These examples use blocking sockets and short text reads. TCP does not preserve message boundaries, and the examples do not implement full message framing or retry partial writes.
