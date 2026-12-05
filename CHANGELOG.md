# Changelog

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
