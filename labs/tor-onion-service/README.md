# Tor Onion Service Lab

A static web page and Tor configuration from a lab on exposing a local HTTP server through an onion service. The submission includes written answers and screenshots of the local page and Tor connection.

## Files

- [site/index.html](site/index.html): self-contained demonstration page.
- [torrc](torrc): forwards onion-service port 80 to `127.0.0.1:8000` and disables the SOCKS proxy.
- [Written answers](docs/answers.txt): forwarding, loopback addresses, reachability, and service identity.
- [Local page](docs/screenshots/local_page.png), [Tor bootstrap](docs/screenshots/bootstrapped.png), and [Tor screenshot](docs/screenshots/tor.jpg): original evidence.
- [Original onion address](examples/original-onion-address.txt): historical address from the submission.

## Preview locally

Requires Python 3. From this lab directory:

```sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory site
```

Open `http://127.0.0.1:8000`. Press Ctrl+C to stop the server.

## Configuration

With Tor already installed, the saved configuration can be read as:

```text
SocksPort 0
DataDirectory ./tor-data
HiddenServiceDir ./onion-service
HiddenServicePort 80 127.0.0.1:8000
```

Running `tor -f torrc` from this directory starts the service while the local HTTP server is running. Runtime directories are ignored by Git. Share only the generated hostname; keep the service's secret key private. Starting with a new identity directory creates a new onion address, so the historical address is not a reusable endpoint.
