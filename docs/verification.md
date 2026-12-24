# Verification

Checked on **December 25, 2026**, using macOS on Apple Silicon, the system C compiler, Make, and Python 3.

| Check | Result |
| --- | --- |
| Root `make -j4` | All eight C executables across four projects compiled without warnings after minor portability fixes |
| Root `make test`: IPv4 calculator | All seven supplied subnet cases passed against Python's `ipaddress` reference |
| Root `make test`: port scanner | All ten checks passed, including temporary loopback open/closed ports, ranges, and invalid arguments |
| Python source parsing | All organized Python files parsed successfully |
| RSS news generation | Produced two entries with distinct GUIDs in a temporary publish directory, from a different working directory |
| Saved RSS XML | Both news and podcast snapshots parsed successfully, with two items each |
| Relative Markdown links | All local file and image destinations resolved |
| Original Git histories | All ten histories retained under `.archive/repositories/`; each repository's `HEAD` resolves after cleanup |

The scanner integration test required permission to listen on loopback outside the restricted execution sandbox. It used no external hosts.

## Scope

The server and client examples were compiled. Their original runtime observations remain linked from their READMEs; those historical observations are not newly repeated runtime tests.

The HTTP client's external endpoint, course feeds, IRC server, and onion service were not contacted. No audio was generated or played, and Tor was not started. Existing media, screenshots, transcripts, and feed snapshots were retained as supplied.

Generated C executables were removed with `make clean` after verification. Run `make` to rebuild them.
