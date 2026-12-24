# IPv4 Subnet Calculator

A command-line subnet calculator using bitwise operations. It prints the netmask, network address, broadcast address, first and last usable addresses, and usable host count.

## Run

Requires Python 3. From this project directory:

```sh
python3 src/ipcalc2.py 192.168.1.42 28
```

```text
IP: 192.168.1.42
Netmask: 255.255.255.240
Network: 192.168.1.32
Broadcast: 192.168.1.47
First usable: 192.168.1.33
Last usable: 192.168.1.46
Usable hosts: 14
```

## How it works

The program packs four octets into a 32-bit integer, constructs the prefix mask, and calculates `network = ip & mask` and `broadcast = ip | (~mask & 0xffffffff)`. It derives the usable range from those two addresses.

The supported prefix range is **/1 through /30**.

## Check

```sh
make test
```

The existing shell harness compares seven input pairs in [tests/networks.txt](tests/networks.txt) with Python's standard-library `ipaddress` module. [Saved output](examples/results.txt) records the original course run.

