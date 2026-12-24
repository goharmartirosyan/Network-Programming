# RSS and Podcast Publishing

A Python publishing exercise that turns text files into an RSS news feed and a podcast feed. The saved submission includes two news posts, two podcast entries, media samples, written answers, and screenshots from iOS readers.

## Files

| Path | Purpose |
| --- | --- |
| `src/make_news.py` | Build RSS 2.0 XML from news entries |
| `src/make_podcast.py` | Build podcast XML, add enclosures, and prepare episode files |
| `src/sound.py` | Original waveform exercise used by the podcast script |
| `data/news.txt` | One `TITLE\|TEXT` news entry per line |
| `data/episodes.txt` | Original `TITLE\|sine-or-square\|FREQUENCY` episode definitions |
| `assets/cover.png` | Podcast cover image |
| `examples/` | Submitted feeds and existing media samples |
| `docs/` | Answers and subscription screenshots |

The course supplied publishing scaffolding; the submitted work includes the square-wave calculation, feed entries, and subscription observations.

## Generate the news feed locally

Requires Python 3.9 or newer. From this project directory:

```sh
PUBLISH_DIR="$PWD/build/public" PUBLISH_BASE_URL=http://127.0.0.1:8000 python3 src/make_news.py
python3 -m http.server 8000 --bind 127.0.0.1 --directory build/public
```

Open `http://127.0.0.1:8000/news.xml` to inspect the XML. Stop the server with Ctrl+C.

The scripts retain the classroom URL convention `BASE/~username/` for channel links and media URLs. The local command above serves the generated XML at `/news.xml`; its embedded links still use that classroom convention. To serve a podcast under that convention locally, place its publish directory at `build/public/~YOUR_USERNAME/` and serve `build/public`.

## Podcast workflow

The original `src/make_podcast.py` requires the `lame` command-line encoder and reads `data/episodes.txt`. It reuses an existing `episodeN.mp3` in the publish directory; its legacy fallback invokes `sound.py` when a file is absent. No new media is needed to review the saved XML, screenshots, or existing audio samples.

| Variable | Purpose | Original default |
| --- | --- | --- |
| `PUBLISH_DIR` | Directory receiving XML and published files | `~/public_html` |
| `PUBLISH_BASE_URL` | Base URL before `/~username/` | `http://the.hell.am` |

Set `PUBLISH_DIR` explicitly to keep output in this project. Keep older entry lines in their original order: GUIDs are based on their line positions, so reordering or deleting entries can change their identity.

## Evidence and limits

- [News feed](examples/news.xml) and [podcast feed](examples/podcast.xml): original submitted XML snapshots.
- [Written answers](docs/answers.md): GUIDs, refresh behavior, enclosure sizes, and observations.
- [RSS screenshot](docs/screenshots/rss.jpeg) and [podcast screenshot](docs/screenshots/podcast.png): two items in each reader.

The feed snapshots reference the original course host and media filenames. The local `first.*` and `second.wav` samples are preserved under their original names; they are not a complete mirror of the published `episodeN.mp3` files. No current availability of the hosted feeds is assumed.
