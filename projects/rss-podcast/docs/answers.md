# Answers

My Unix username:gohar_martirosyan

Public RSS feed URL: https://the.hell.am/~gohar_martirosyan/news.xml

Public podcast feed URL: https://the.hell.am/~gohar_martirosyan/podcast.xml

RSS reader and operating system used: NetNewsWire IOS

Podcast player and operating system used: Podcasts IOS

## RSS

1. Where did you find the first and second `<item>` elements in `news.xml`?
Both <item> elements are inside <channel> in news.xml. The second post appears first because the script puts newer posts at the top.
2. What is `<guid>` for? What happens if an old GUID changes?
<guid> identifies an entry so the reader can recognize it across refreshes. Changing an old entry’s GUID may make the reader treat it as a new post.
3. What did you observe after refreshing the feed reader?
After I refreshed the feed, the second post appeared in the reader next to the first one, so the feed showed both posts. I did not have to notify the subscriber myself. The reader downloaded news.xml again, saw an <item> with a new <guid> that it had not seen before, and displayed it as a new entry. The first post stayed the same, because its GUID had not changed.
## Podcast

4. What is the difference between an ordinary RSS item and a podcast RSS item?
An ordinary RSS item contains information such as a title and description. A podcast item also includes an <enclosure> containing the audio file’s URL, size in bytes, and media type.
5. What is the value of `length` in your first `<enclosure>`? What does it measure?
The first episode’s enclosure has length="21115". This measures the MP3 file’s size in bytes. It matches the output of wc -c and the HTTP Content-Length header.
6. What changed in the XML after you added the second episode?
The XML gained a second <item> with its own title, GUID, and enclosure pointing to episode2.mp3. The new episode appears first, while the original episode and its enclosure remain unchanged.
7. Did you hear both waves in your podcast app? How are the sounds different?
I heard both episodes in my podcast app. The 440 Hz sine wave sounded smooth and higher pitched. The 220 Hz square wave sounded buzzier and lower pitched.
## Screenshots

![Both RSS posts](screenshots/rss.jpeg)
![Both podcast episodes](screenshots/podcast.png)
