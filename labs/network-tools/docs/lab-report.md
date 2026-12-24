# Command-Line Network Tools: Results

## Subnet calculations

The saved `ipcalc` outputs compare two masks for `192.168.1.13`:

| Value | /24 | /29 |
| --- | --- | --- |
| Network | `192.168.1.0` | `192.168.1.8` |
| Broadcast | `192.168.1.255` | `192.168.1.15` |
| Usable hosts | 254 | 6 |

The complete outputs are saved as [ipcalc1.txt](../examples/ipcalc1.txt) and [ipcalc2.txt](../examples/ipcalc2.txt).

## Netcat connections

In the local connection experiment, text typed in either terminal appeared in the other. Netcat established a bidirectional TCP stream, forwarding standard input from one end to standard output at the other.

The peer connection experiment used port **1025** and showed the same two-way behavior.

## Local and remote Finger queries

The local query read the `.project` and `.plan` files created in the local home directory. The remote query returned login-session information and a “No Plan” message because those files had not been created on the remote host.

A local Finger query and a network query can therefore return different information: they ask different machines about their user accounts.

## Request formatting

The recorded answer explains that a raw Finger request needs a CRLF line ending (`\r\n`). The dedicated Finger client formats the request automatically; a raw TCP tool requires the sender to supply that formatting.

## Services on demand

The written explanation describes `inetd` as a shared listener that starts a service when a request arrives. This avoids keeping many idle service processes running and consuming memory on older systems.

## Empty requests and privacy

The report records that an empty Finger request revealed logged-in usernames, terminal lines, idle times, and connecting source addresses. Exposing that information can reveal account names and details about users' connections and activity.

## Protocol and client program

The submitted explanation distinguishes the protocol's syntax and formatting rules from the client program that automates them. A specialized client and a raw TCP tool can communicate with the same service when they send the expected request format.
