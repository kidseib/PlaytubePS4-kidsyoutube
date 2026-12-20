<h1 align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="images/logo-on-dark.png">
    <img alt="Playtube" src="images/logo-on-light.png" width="300">
  </picture>
</h1>

<p align="center"><b>Playtube Kids</b> — YouTube Kids on the PlayStation 4, for consoles running homebrew (GoldHEN).<br>
Its own app beside Playtube, its own videos and search, a parent code, and a related-videos rail the grown-up
player doesn't have.</p>

<p align="center">
  <a href="https://github.com/kidseib/PlaytubePS4-kidsyoutube/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/kidseib/PlaytubePS4-kidsyoutube?label=kids%20release&color=0070d1"></a>
  <img alt="PS4 with GoldHEN" src="https://img.shields.io/badge/PS4-GoldHEN-003791">
  <img alt="Title id PLTB00002" src="https://img.shields.io/badge/title%20id-PLTB00002-c4302b">
  <img alt="15 languages" src="https://img.shields.io/badge/languages-15-c4302b">
  <a href="LICENSE"><img alt="Licence GPL-3.0" src="https://img.shields.io/badge/licence-GPL--3.0-blue"></a>
</p>

<p align="center">
  <a href="https://github.com/kidseib/PlaytubePS4-kidsyoutube/releases/latest/download/Playtube-Kids.pkg"><img alt="Download Playtube Kids for PS4" src="images/download.png" width="281"></a>
</p>

<p align="center"><sub><code>Playtube-Kids.pkg</code> — 51.2 MiB, title id <code>PLTB00002</code>.
Installs beside the ordinary Playtube, never over it.</sub></p>

![The kids home](images/screens/kids-home.jpg)

## What this repository is

This is the home of **Playtube Kids**: a fork of [LowganDev's Playtube](https://github.com/LowganDev/PlaytubePS4)
that puts the children's app first. Playtube itself is a YouTube client for the PS4 — no ads, sponsor segments
skipped, your account if you want it. The kids mode started as a setting inside that app; here it is its own
package, its own title id and its own data folder, so a console can hold both apps at once and a child's watching
never touches a grown-up's account, history or settings.

The ordinary app is still built from this repository, unchanged and with its own package (`PLTB00000`), so fixes
here can go both ways with upstream. What is new is on the kids side.

## Playtube Kids

- **YouTube Kids' own catalogue:** the home by shows and music, its search, and its content setting (Preschool,
  Younger, Older) — not YouTube with a filter on top.
- **A related-videos rail:** during a video, ↓ shows the bar, ↓ again opens **Related videos** over the picture.
  ← / → browse it, **✕** plays the video under the focus, **↑** or **◯** closes it and the video carries on where
  it was. The rail sits on its own surface so the titles stay readable over a bright cartoon.
- **A parent code:** the settings stay behind it, so the content setting and the way out of kids mode are the
  grown-ups' to change.
- **A first-launch setup for the kids app:** the language, the video quality and autoplay, and nothing else — no
  Google account, no home topics, no grown-up preferences.
- **Picks up where it was:** a video that was playing when the console went to a game or to rest mode starts again
  when you come back, and a video left half-watched resumes from where it stopped.
- **A crash report that goes to the right place:** after a crash, the kids app offers a QR code to a ready-made
  issue on this repository, never on the ordinary Playtube's.
- **Nothing of the account follows the children:** no history, no comments, no likes, no subscriptions. The kids
  app has its own `/data/PlaytubeKids` (settings, each PS4 account's progress, `playtube.log`).
- **Not a second-class citizen:** the same player, the same 1080p and live streams, the same controller-first
  interface, 15 languages, and updates offered in its own settings.
- **Its own build:** CI builds `PLTB00002` next to the ordinary package, refuses a package whose title id is not
  the job's, and attaches the kids package to the release.

![The related-videos rail](images/screens/kids-related.jpg)

<sub>Both screenshots are the Linux build of the kids app against the test server, so the thumbnails there are
stand-ins; the layout, the titles and the bar are the ones on the console.</sub>

## The ordinary Playtube, same code

- **No ads, no sponsors:** [SponsorBlock](https://sponsor.ajay.app) skips sponsors, self-promotion, reminders,
  intros and outros.
- **Made for the controller:** a home by topics with a row of Shorts, a smooth interface at 60 frames a second,
  its buttons always shown on screen.
- **Your TV's remote:** with HDMI-CEC, Playtube answers the TV's remote, no controller needed (turn on "Enable
  HDMI Device Link" in the PS4's settings).
- **Playback up to 1080p and live streams,** with chapters (L2 / R2 jump between them), a picture of where you
  land while seeking, the time the video ends, the volume, the picture's size and subtitles of the size you like.
- **Shorts** played upright, ↑ / ↓ to the next one.
- **Picks up where you left off:** a red bar under the videos you started, a queue (△ on any video) played before
  the next suggestion.
- **Downloads:** keep a video on the console and watch it later, even without a connection, sorted into groups and
  searchable (the Downloads tab).
- **Pre-load** (off by default): the video is read ahead onto the console's disk, for a connection that cannot
  keep up.
- **Your account, if you want it:** sign in with a code on your phone for your recommendations, subscriptions,
  history, watch later and playlists; like, subscribe, save; what you watch goes into your YouTube history (a
  setting turns it off).
- **Or no account at all:** follow channels and keep a history on the console only, tied to no Google account
  (from upstream 1.3.0). None of that exists in the kids app.
- **Channels:** your subscribed channels in a tab of their own, with their subscribers, and a dot on what is new.
- **Live chat** beside a live stream, and **comments** beside a video, with dislike counts from
  [Return YouTube Dislike](https://returnyoutubedislike.com).
- **Shorts only when you want them:** a setting hides them everywhere but in search.
- **[DeArrow](https://dearrow.ajay.app):** an option (off by default) that replaces the (often clickbait) thumbnails
  and titles with the ones its community chose.
- **For the whole household:** one profile per PS4 account, 15 languages, an accent colour of your choice, a
  clock as the screensaver, and updates offered at the top of the settings and downloaded in one press, with what is
  new in them.

![Home](images/screens/home.jpg)

![Downloads](images/screens/downloads.jpg)

![Settings](images/screens/settings.jpg)

<sub>Screenshots of the ordinary app from the Linux build. The home shows the latest videos of V2F, Feldup,
Théorus, Underscore_ and POTATOZ.</sub>

## Keeping up with upstream

Upstream releases are merged into `main`, with the kids features re-checked after each merge (gates, setup, crash
reports, updates, package identity). The steps and the files that conflict every time are in
[docs/SYNCING.md](docs/SYNCING.md). `main` is the authoritative branch; releases are tagged on it.

## Alternatives

- For the adult side, the official YouTube PKG with the [yt_adskip_ps4](https://github.com/earthonion/yt_adskip_ps4)
  plugin by earthonion: a GoldHEN plugin that skips the ads and the sponsored segments in YouTube's own app.

Playtube is not affiliated with Google or YouTube.

## Requirements

- A PS4 with GoldHEN (both apps are homebrew packages; the console's firmware and saves are not touched).

## Installing

1. Download `Playtube-Kids.pkg` with the button at the top, copy it to the console (USB
   drive or FTP) and install it from GoldHEN → Debug Settings → Package Installer. It shows up as **Playtube
   Kids**, beside the ordinary Playtube.
2. The ordinary app, if you want it too, is `Playtube.pkg` from the same release or
   from [upstream](https://github.com/LowganDev/PlaytubePS4/releases/latest): title id `PLTB00000`, which replaces
   an earlier Playtube installed with that id and takes over its sign-in and recent searches at the first start.

The two packages are independent: different title ids (`PLTB00002` / `PLTB00000`), different data folders
(`/data/PlaytubeKids` / `/data/Playtube`), each with its own settings, sign-in and watching progress.

Before installing: back up your saves and settings, never power off the console while a package is installing,
and prefer external storage for testing builds.

## Updating

Both apps show a banner at the top of their settings when a newer version of their own package is published.
Download it there; it goes to `/data/pkg`, then install it from GoldHEN → Debug Settings → Package Installer.

## Building

Linux (development): `cmake --preset linux-debug && cmake --build --preset linux-debug`, then
`ctest --preset linux-debug` for the tests.
PS4 package: `scripts/build-ps4.sh` (Docker, with the OpenOrbis toolchain and the PS4 libraries of the
`deps` release). `PLAYTUBE_KIDS=1 scripts/build-ps4.sh` builds the kids package instead (it installs beside the
ordinary one); `PLAYTUBE_DEV=1` builds the development app.

## Licence and source

Playtube is free software under the GNU General Public License v3.0 (see [LICENSE](LICENSE)). It is built with
third-party components under their own licences, listed in [THIRD_PARTY_LICENSES](THIRD_PARTY_LICENSES). This fork
keeps the same licence, and its history and its upstream live at
[LowganDev/PlaytubePS4](https://github.com/LowganDev/PlaytubePS4).
