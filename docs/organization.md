# Organization notes

Programming projects live in `projects/`; reports, transcripts, and configuration exercises live in `labs/`. Folder names describe their subject.

## Folder mapping

| Original folder | Current location |
| --- | --- |
| `port-scanner-gohar` | `projects/tcp-port-scanner/` |
| `forky-gohar` | `projects/tcp-server-models/` |
| `ipcalc2-gohar/python` | `projects/ipv4-subnet-calculator/` |
| `-select-lab-gohar` | `projects/select-tcp-server/` |
| `client-template-gohar` | `projects/tcp-http-clients/` |
| `rss-gohar` | `projects/rss-podcast/` |
| `irc-lab-gohar` | `labs/irc/` |
| `lab-tor-gohar` | `labs/tor-onion-service/` |
| `goharmartirosyanlab-2/_goharmartirosyan` | `labs/routing-and-ttl/` |
| `goharmartirosyanlab-2/goharmartirosyanlab-2` | `labs/network-tools/` |

## Collection contents

Project folders contain implementations, usage instructions, and any associated tests or recorded outputs. Lab reports contain recorded observations and written explanations. Unused templates, duplicate working copies, assignment handouts, and submission checklists have been removed.

The course-provided poll server remains because the saved process output and written comparison use it. Supporting scripts used by the RSS and podcast project remain with that project.

## Original Git histories

The ten original repository histories are stored in `.archive/repositories/`. This local directory is ignored by Git.

Inspect a history from the collection root:

```sh
git --git-dir=.archive/repositories/forky-gohar.git log --oneline
```

To recover a committed revision into a new folder:

```sh
mkdir forky-gohar-restored
git --git-dir=.archive/repositories/forky-gohar.git archive HEAD | tar -x -C forky-gohar-restored
```

The organized root has not been initialized as a new Git repository. No commits or pushes were made.

## Build and maintenance

- Each C project has a Makefile and an ignored `build/` directory.
- The scanner test uses temporary loopback sockets.
- Subnet test cases and their reference harness live in `tests/`.
- RSS inputs, media, screenshots, and cover art have dedicated folders.
- Small portability fixes allow the C projects to build cleanly on macOS.

See [verification](verification.md) for check results and their scope.
