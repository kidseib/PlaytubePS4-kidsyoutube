# Changelog

## 1.5.0 (2026-12-20)

Upstream 1.7.1 is merged here (upstream 1.4.0 through 1.7.1), adapted for the kids app; the kids features stay as
they were.

- Playtube could close at start with CE-34878-0 on the PS4 because its threads shared one number (upstream 1.5.1,
  from the crash reports of 1.4.3). Also fixed: a WebP picture could damage memory while loading (upstream 1.4.3).
- Seeking works along the timeline again: Down selects the progress bar, Left / Right and the left stick move 2 s
  a press, L1 / R1 move 10 s, L2 / R2 move between chapters, and held they go faster (upstream 1.7.0 and 1.7.1).
- The settings are in six cards, each a page of its own; the update check moved to About, and the kids mode switch
  stays in Home and videos (upstream 1.7.0). The kids app's own parent screen is unchanged.
- Suggestions and the video description in the player (upstream 1.4.0): the ordinary app gets both; the kids app
  keeps its related-videos rail, and the suggestions never open there.
- Downloads in groups, with search and disk space, and Pre-load (upstream 1.5.0 and 1.6.0): the ordinary app gets
  them; the kids app hides Download and refuses downloads and the Downloads tab, so nothing of a child's watching is
  kept on the console.
- A Channels tab, what's new dots on Subscriptions and Channels, and what's new in the settings (upstream 1.6.0 and
  1.7.0): the ordinary app gets them; the kids app cannot reach those tabs or the dots.
- Arabic, a larger interface, playback speed and subtitles kept between videos, and the update download's state
  staying correct when its page closes (upstream 1.4.1, 1.4.2, 1.7.0).
- The crash report asks what you were doing before the crash, and still opens a new issue on this repository in the
  kids app (upstream 1.4.3).
- Fixed for the kids app: the kids mode switch was missing from the new settings pages; Download appeared in the
  kids player; the new tabs (Channels, Downloads, Library, Subscriptions) could be opened by code in the kids mode;
  the related rail conflicted with the new timeline and suggestions focus levels; the console history settings and
  the new local data are refused in the kids mode.
- The ordinary app still builds as Playtube, title id `PLTB00000`; the kids app still builds as Playtube Kids, title
  id `PLTB00002`, data folder `/data/PlaytubeKids`, with its own updates and crash reports.

## 1.7.1 (2026-12-18)

- Finer seeking: Left / Right and the left stick move 2 s a press, L1 / R1 move 10 s, and L2 / R2 now jump between
  chapters (a minute without chapters). Held, they go on faster. (requested by @Tony7750)

## 1.7.0 (2026-12-18)

- The settings in six categories: Display, Playback, Home and videos, SponsorBlock, Account and history, and
  About. Each is a card with its icon that opens a page of its own.
- The player's progress bar can be selected: Down from the video selects it (thicker, with a round handle) and
  Left / Right move along it; Down again goes to the buttons, Up back. The part of the video already loaded
  always shows on it. (requested by @jinzaikoza-maker)
- Fixed: once the bar was brought up, Left / Right and the left stick went from one button to the next instead of
  moving along the timeline; only L1 / R1 sought. Down now selects the timeline, where they seek. (reported by
  @Tony7750)
- A dot shows what is new since your last visit: on the Subscriptions tab and its new videos, and on the
  Channels tab and the channels with something new. (requested by @jinzaikoza-maker)

## 1.6.0 (2026-12-17)

- Downloads in groups: Triangle on a download puts it in a group, new or existing, moves it to another one or
  takes it out. A group is one card in the Downloads tab and opens on its videos; Triangle on it renames or
  deletes it (its videos stay). (requested by @jinzaikoza-maker)
- Search the downloads by title or channel: the button at the top of the Downloads tab, or Triangle on a
  download. (requested by @jinzaikoza-maker)
- The Downloads tab shows the space the downloads take and the space left on the console. (requested by
  @jinzaikoza-maker)
- A Channels tab: your subscribed channels with their picture and subscribers, those with the newest videos first.
  Without an account, the channels followed on the console. (requested by @jinzaikoza-maker)
- In the player, Circle or Up on the row of buttons hides the bar at once instead of leaving it on screen; the
  video goes on. (requested by @jinzaikoza-maker)
- What's new, in the settings: each version and what it brought. Before an update downloads, its window shows
  what is new in it. (requested by @jinzaikoza-maker)
- Fixed: a white frame grew to the edges of the screen when a video started or its bar was hidden. The frame that
  follows the focus flew to the player itself.

## 1.5.1 (2026-12-16)

- Fixed: Playtube could close at start with the error CE-34878-0. The PS4's C library gave all of Playtube's
  threads the same number, so two of them starting together looked like an endless loop. (reported by @yukera
  and @synixsynix404-collab)

## 1.5.0 (2026-12-15)

- Downloads: Download, in the player's row, keeps a video on the console to watch it later, even without a
  connection (not for live streams and Shorts). The new Downloads tab, just before the settings, shows how far each
  one got and how fast; Cross plays a finished one, Triangle pauses, resumes or deletes one. A download picks up
  where it stopped the next time Playtube opens, and stops with a message when the console runs short of space
  (Playtube always leaves 1 GB free). (requested by @jinzaikoza-maker)
- Pre-load, a new setting (off by default): Playtube reads the video ahead onto the console's disk, 10 minutes, 30
  minutes or the whole video, so that a slow connection does not stop it; the part already loaded shows on the
  progress bar. It takes at most 9 GB, never the disk's last GB, and nothing stays once the video is closed.
  (requested by @jinzaikoza-maker)
- The interface runs at 60 frames a second instead of 30. (contributed by @laika02)
- Quicker navigation: shorter animations, a held direction repeats sooner, and a row of videos moves only when the
  focus reaches its edge. (contributed by @laika02)

## 1.4.4 (2026-12-14)

- A faster interface: only the parts of the screen that changed are drawn again. On a PS4, the menus are drawn
  in about half the time, and a video skips far fewer pictures while the player's bar is shown. (contributed by
  @laika02)

## 1.4.3 (2026-12-13)

- A crash while pictures load is fixed: thumbnails in the WebP format (DeArrow's, and some of YouTube's) could
  damage the app's memory on the console.
- The crash report now holds the crash itself (it could hold a later fault of the report's own making), and it
  asks what you were doing when Playtube stopped.

## 1.4.2 (2026-12-11)

- Playtube in Arabic: choose it in the settings, or it is picked by itself when the console is in Arabic. The
  layout itself is not mirrored yet. (requested by @alaa6a27)

## 1.4.1 (2026-12-09)

- The playback speed and the subtitles you chose stay from one video to the next, and when Playtube is started
  again, until you change them. Live streams always play at normal speed. (requested by @Tony7750)

## 1.4.0 (2026-12-07)

- Suggestions in the player: from the row of icons, press down to see the videos YouTube proposes after this one
  (your queue and the rest of the playlist first). Cross plays one, Triangle adds it to the queue.
- The video's description: a new icon in the player opens it beside the playing video, with the views and the date.
- A larger interface, closer to YouTube on a TV: three videos across the screen instead of four. "Interface size"
  in the settings brings the former size back.
- The home's rows only show videos: no more channels or playlists among them.
- Fixed: some arrow symbols in titles and descriptions showed as empty boxes.

## 1.3.0 (2026-12-04)

- Playtube without a Google account: follow channels, see their latest videos in the Subscriptions tab and keep a
  history, all of it on the console only. When you sign in later, Playtube offers to add those channels to your
  account. The history on the console can be turned off or cleared in the settings.
- A setup at the first launch: the language, a Google account or a local one, the topics of the home and a few
  preferences. It can be skipped, and run again from the settings.
- The left stick moves in the menus and seeks in the player, like the arrows.
- After a crash, Playtube offers to report it at its next start: a QR code opens a ready-made report on GitHub with
  the crash's details, nothing is sent without you. It can be turned off in the settings.
- A video that was playing when the console went to a game or to rest mode starts again when you come back.
- An age-restricted video now says so: YouTube only gives them to a signed-in account whose age is confirmed, and
  Playtube cannot play them.
- Fixed: in a dialog, two buttons with long labels could go past its edge.
- Known limit: without an account, the Subscriptions tab also lists the channels' Shorts (YouTube's public feed
  does not tell them apart).

## 1.4.0 (2026-12-05)
Upstream 1.3.0 is merged here, adapted for the kids app; the kids features stay as they were.

- Follow channels and keep a history on the console, without a Google account (upstream 1.3.0). The ordinary app
  gets them; the kids app never follows, never keeps a history and never lists one, and its screens cannot reach the
  Subscriptions or Library tabs.
- A setup at the first launch (upstream 1.3.0): the language, the topics of the home and a few preferences, skipped
  if wanted and run again from the settings. The kids app's setup has no Google account page and only offers the
  choices that apply to children (quality, autoplay).
- A video that was playing when the console went to a game or to rest mode starts again when you come back (upstream
  1.3.0). It applies to the kids player too; the progress it resumes from is the same profile file as before.
- After a crash, the app offers to report it at its next start, with a QR code to a ready-made GitHub issue (upstream
  1.3.0). The kids app's report goes to this repository, never to the ordinary Playtube's.
- The left stick moves in the menus and seeks in the player, like the arrows. The two implementations (this fork's
  1.3.2 and upstream 1.3.0) are merged into one: upstream's thresholds and diagonal rule, plus a quick reversal that
  follows the stick, and nothing pressed while a stick springs back.
- An age-restricted video says so instead of failing silently (upstream 1.3.0).
- Fixed: in a dialog, two buttons with long labels could go past its edge (upstream 1.3.0).
- Fixed: on some firmware versions (reported on 6.72), Playtube showed in a quarter of the screen; the console's own
  shaders are read in the order they list their inputs (upstream 1.2.2).
- Everything of the kids app is unchanged: YouTube Kids' catalogue through WEB_KIDS, the content setting, the parent
  code, the related-videos rail, `/data/PlaytubeKids`, the title id `PLTB00002` and its own update check.

## 1.3.2 (2026-11-30)

- Fixed: the left stick did not move around the app — only the D-pad did. It now navigates, one step per push, and
  goes on repeating while it is held; it lets a direction go once the stick comes back near the centre, so it does not
  fight the D-pad.

## 1.3.1 (2026-11-30)

- Fixed: the update check could not read a release tag with a suffix, such as `v1.3.0-kids.2`, and so never offered a
  new release. A tag's suffix is now left out of the version: `v1.3.1-kids.1` is version 1.3.1.
- L1 and R1 switch between the tabs, from anywhere on a tab screen (from upstream 1.2.1).
- Fixed: on a PS4 Pro, Playtube filled only a quarter of the screen — the SDL2 build no longer sets the console up in
  3840x2160 (from upstream 1.2.1).
- The log says whether the console is a Pro and what display mode, window and drawable the app got (from upstream
  1.2.1).

## 1.3.0 (2026-11-29)

- A kids mode (off by default, Settings › Children › Kids mode): Playtube shows YouTube Kids instead of YouTube on
  this console, with its home by category, its search and its videos only. Children navigate with the same
  controller; the D-pad moves, ◯ plays, △ opens a playlist.
- The kids mode follows YouTube Kids' content setting (Preschool, Younger, Older), chosen by a parent. A parent
  code (4 to 8 digits, typed twice and kept only as a hash) opens the parents' screen, where the setting changes and
  the mode is left; without a code, the screen opens straight away.
- Nothing of the account in the kids mode: no watch history, no likes, no comments, no subscriptions, no
  SponsorBlock, no DeArrow, no queue.
- Made-for-kids videos play: the kids player, then the embedded player, are tried before the other clients, which
  refuse those videos.
- The kids mode has its own package for a console that keeps both apps: `PLAYTUBE_KIDS=1` builds `Playtube Kids`
  (title id `PLTB00002`, its own `/data/PlaytubeKids`), which installs beside the ordinary Playtube, shares none of
  its settings or sign-in, opens straight on the kids mode, and asks its own repository for updates.
- That kids package shows YouTube Kids' own icon on the console's home screen (`resources/ps4/kids/`); the other
  builds keep Playtube's.

## 1.2.0 (2026-11-21)

- The player is tidier: one row of round icons under the progress bar, the settings (quality, speed, volume,
  picture, audio track) in their own panel, the channel's picture beside its name.
- Added HDMI-CEC support: your TV's remote works in Playtube (arrows, OK, Back), if "Enable HDMI Device Link" is on
  in the PS4's settings and your TV is compatible.
- When YouTube's anti-bot check blocks the connection, Playtube says so (the block is temporary and signing in
  does not lift it) instead of YouTube's "sign in to confirm you're not a bot", and asks YouTube much less while it
  lasts.
- What plays next by itself is no longer a video already played since Playtube was started.
- Where you are in a video is sent to your YouTube history every 2 minutes instead of every 30 seconds.
- Fixed: the videos watched no longer went into the YouTube history (YouTube now asks for more than before).
- Fixed: a video whose stream YouTube cut on the way stopped as if it had ended; it now starts again from where it
  was.
- Fixed: when a video's page did not come, nothing played after it and the player closed; the page is now asked
  again.
- Fixed: some videos filled the log with the same warning.

## 1.1.1 (2026-11-18)

- Fixed: after Playtube had been open for hours, every video played in 360p whatever the quality chosen.
- Fixed: once the update was downloaded, the text of the banner at the top of the settings went past it.

## 1.1.0 (2026-11-15)

- Fixed: some videos (a picture 1080 pixels wide, often a song over a still picture) closed Playtube a few
  seconds after they started or when they were closed.
- DeArrow: an option (off by default) replaces clickbait titles and thumbnails with the ones the DeArrow
  community chose.

## 1.0.0 (2026-11-14)

- First version of Playtube.
- Fixed: a video resumed after a pause of several minutes closed Playtube (CE-34878-0); after a very long pause
  the video now asks YouTube for new addresses and goes on from the same second.
