#!/usr/bin/env python3
"""Exercise the scanner against local sockets without external services."""

from pathlib import Path
import socket
import subprocess
import sys


def main():
    executable = str(Path(sys.argv[1]).resolve())

    def run(*arguments):
        return subprocess.run(
            [executable, *arguments], capture_output=True, text=True, timeout=10
        )

    def check(condition, message):
        if not condition:
            raise AssertionError(message)
        print(f"PASS: {message}")

    result = run("--help")
    check(result.returncode == 0 and "Usage:" in result.stdout, "help output")

    # Keep the closed port bound without listening so it cannot be reused.
    with socket.socket() as listener, socket.socket() as closed:
        listener.bind(("127.0.0.1", 0))
        listener.listen(16)
        closed.bind(("127.0.0.1", 0))
        open_port = listener.getsockname()[1]
        closed_port = closed.getsockname()[1]
        expected = f"127.0.0.1:{open_port} open\n"

        result = run("-t", "127.0.0.1", "-p", f"{open_port},{closed_port}",
                     "-j", "2", "-w", "200")
        check(result.returncode == 0 and result.stdout == expected,
              "port list reports the listener and omits the closed port")

        result = run("-t", "127.0.0.1-127.0.0.1", "-p",
                     f"{open_port}-{open_port}", "-j", "1")
        check(result.returncode == 0 and result.stdout == expected,
              "inclusive address and port ranges")

        result = run("-t", "127.0.0.1", "-p", str(closed_port))
        check(result.returncode == 0 and result.stdout == "",
              "no open ports produces empty output")

    for label, arguments in [
        ("missing targets", ["-p", "80"]),
        ("zero port", ["-t", "127.0.0.1", "-p", "0"]),
        ("descending port range", ["-t", "127.0.0.1", "-p", "90-80"]),
        ("empty port list item", ["-t", "127.0.0.1", "-p", "80,,81"]),
        ("zero jobs", ["-t", "127.0.0.1", "-p", "80", "-j", "0"]),
        ("zero timeout", ["-t", "127.0.0.1", "-p", "80", "-w", "0"]),
    ]:
        result = run(*arguments)
        check(result.returncode != 0 and bool(result.stderr), f"rejects {label}")


if __name__ == "__main__":
    main()
