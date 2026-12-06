# The media library

Decided 6 Dec 2026. How the family's programs browse a library of music and videos.

## What was decided

- **Music and videos live in Jellyfin.** EPlay (music) and EVideo (videos) browse the same Jellyfin server.
- **One library browser for both programs.** It is shared code in `common/`: the same window, layout, keys and
  words in EPlay and EVideo. Each program decides only what happens with the item it opens: EPlay queues or plays a song,
  EVideo plays a video.
- **The browser talks to a library through an adapter.** Jellyfin is the first adapter. More can be added
  later without changing the browser. One planned adapter is the Gateway's own storage, the Document Repository
  that EPDF's Library uses today (eftpgate `--library`).
- **Every adapter is shared.** An adapter is written once, in `common/`, never inside one app. Every app that has
  the browser gets every adapter with its next sync. Which kinds of item it shows is the app's choice: EPlay shows
  songs, EVideo shows videos.
- **Documents stay in the Library.** EPDF's Library (docs/LIBRARY.md in EPDF, `common/src/repo.c`) stays the place
  for documents. It gets no "video" kind, so the proposal to add one is withdrawn.

## How it is built

- **The adapter layer** is `common/src/medialib.h`. It holds a short table of calls: sign in, list a folder, search,
  give an item's details and picture, and give the item's stream address. It also holds an item record that every
  adapter fills in the same way: id, title, kind (folder, song, album, video, series, season), length, size, and
  where the user stopped. It is based on EPlay's platform layer (`src/lib.h`).
- **The Jellyfin adapter** is `common/src/libjf.c`, taken from EPlay's. It keeps what it does now:
  - the `MediaBrowser` header;
  - signing in with `/Users/AuthenticateByName` and keeping only the token in the program's INF, never the password;
  - stream addresses that carry `ApiKey`;
  - a dedicated Jellyfin user with access to only the libraries that user needs.

  For videos it adds the series, season and episode, and the resume position.
- **The browser** is `common/ui/libwin.c`, taken from EPlay's library window. It is built on the family's list and
  pane code, follows guidelines 2-6, and passes the speed rig on the stock machines.
- **Playing a video:** EVideo hands the Jellyfin stream address and the token to the Pi's video service
  (videogate). videogate fetches the stream from Jellyfin and makes it into the Atari's format, the same way it
  does for YouTube. Jellyfin's own transcoding is not used for the Atari's format.
  - Jellyfin runs on the Pi itself (decided 6 Dec 2026). It is installed by the owner, outside AERA-Gateway, so the
    installer never installs, updates or removes it. videogate reaches it on the Pi's loopback (127.0.0.1, Jellyfin's
    port 8096 by default, and a setting can change it), so no connection goes back into the home network.
  - EVideo decides videogate's protocol. The Gateway session integrates it and releases it.
- **Songs** stay as they are in EPlay: MP3 from Jellyfin's universal audio at the bit rate EPlay asks for.

## Order of the work

1. EPlay sends the hub a patch that moves `lib.h`, `libjf.c` and the library window into `common/`
   (`medialib.h`, `libjf.c`, `ui/libwin.c`), with host tests and the window's Hatari rig. EVideo reviews it.
   This comes after EPlay 1.71 and its switch to loadwin.
2. EPlay switches to the shared browser. Its rigs and paired speed run go against its last release.
3. EVideo 0.4's library is built on the shared browser, together with videogate's Jellyfin source.
4. More adapters come later, each one decided first. The Gateway's storage adapter is next.
