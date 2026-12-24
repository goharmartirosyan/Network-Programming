# IRC over a Raw TCP Connection

A protocol experiment using Netcat to talk directly to an IRC server, without a dedicated IRC client.

## Evidence

The [saved session](examples/irc-session.txt) records server notices, registration replies, a channel join, the channel topic and user list, and chat traffic. It preserves the original transcript, including the literal `\r\n` markers and imperfect commands.

## Protocol outline

A client registers with `NICK` and `USER`, joins with `JOIN #channel`, and sends text with `PRIVMSG #channel :message`. Server `PING` requests need matching `PONG` responses. IRC lines end with CRLF, and numeric replies communicate events such as welcome messages and the end of a user list.

The transcript is historical evidence from the course server. This folder has no custom executable, build step, or automated tests; reviewing the saved session does not require reconnecting to the server.
