# Routing, TTL, and Traceroute: Results

These measurements and explanations come from the recorded course experiments. Addresses describe the environment at the time of the lab.

## Server configuration

| Item | Recorded value |
| --- | --- |
| IPv4 address | `212.34.250.14` |
| Network mask | `255.255.255.240` |
| Ethernet address | `58:9c:fc:01:f0:a5` |
| Default gateway | `212.34.250.9` |

## Manual TTL experiment

The recorded replies to probes toward `8.8.8.8` were:

| Probe TTL | Responding address |
| --- | --- |
| 1 | `212.34.250.9` |
| 2 | `169.254.1.1` |
| 3 | `185.48.241.8` |
| 4 | `185.48.240.56` |
| 5 | `185.48.240.57` |

The TTL 1 response came from the recorded default gateway. Increasing the TTL revealed routers farther along the path.

## Route comparison

The saved comparison lists the first four hops from three starting networks:

| Hop | Server | Lab Windows machine | University Wi-Fi |
| --- | --- | --- | --- |
| 1 | `212.34.250.9` | `10.2.2.1` | `10.105.0.1` |
| 2 | `169.254.1.1` | `10.1.0.15` | `10.1.0.15` |
| 3 | `185.48.241.8` | `10.88.0.1` | `10.80.0.1` |
| 4 | `185.48.240.56` | `5.77.254.61` | `5.77.254.61` |

The routes differed near their starting points. The two university routes shared some later hops, while the server used a different initial path.

## Local and public addresses

| Recorded environment | Local IPv4 address | Address seen by the external service |
| --- | --- | --- |
| Server | `212.34.250.14` | `212.34.250.14` |
| Windows configuration measurement | `10.105.2.127` | `5.77.254.89` |

The server's two addresses matched. The Windows measurement showed different local and public addresses, illustrating address translation between the host and the Internet. The recorded Windows configuration listed gateway `10.105.0.1`; the separate lab-machine route comparison above listed a different first hop.

## Written explanations

- A host needs to know the next hop, rather than every router on the route to a destination.
- Each forwarding router decreases the packet's TTL by one.
- When the TTL expires, the packet is discarded; an ICMP Time Exceeded response can identify the router where it expired.
- TTL prevents packets from circulating indefinitely when routing loops occur.
- Traceroute discovers successive hops by varying probe TTL values and observing responses.
- Different starting networks can take different routes to the same destination because their locations, providers, and routing decisions differ.
