# Command-Line Network Tools

An introductory lab using existing Unix tools to explore subnets, TCP ports, and application protocols.

## Included work

- [Lab report](docs/lab-report.md): recorded results and explanations about subnetting, Netcat, and Finger.
- [IPv4 /24 output](examples/ipcalc1.txt): `192.168.1.13/24`, with 254 usable hosts.
- [IPv4 /29 output](examples/ipcalc2.txt): `192.168.1.13/29`, with 6 usable hosts.

## Subnet comparison

| Value | /24 example | /29 example |
| --- | --- | --- |
| Network | `192.168.1.0` | `192.168.1.8` |
| Broadcast | `192.168.1.255` | `192.168.1.15` |
| First usable | `192.168.1.1` | `192.168.1.9` |
| Last usable | `192.168.1.254` | `192.168.1.14` |
| Usable hosts | 254 | 6 |

The report distinguishes an application protocol's formatting rules from a client program that automates those rules.
