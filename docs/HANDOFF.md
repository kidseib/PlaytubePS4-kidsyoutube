# Handoff

Updated: 2026-12-20

## Current state

- Fork: `kidseib/PlaytubePS4-kidsyoutube` (GPL-3.0), `main` is the authoritative branch.
- Upstream merged into `main` so far: **LowganDev/PlaytubePS4 1.7.1** (the previous base was 1.3.0).
- Version in `CMakeLists.txt` and `CHANGELOG.md`: **1.5.0** (not tagged or released yet; the owner publishes
  PKGs and tags `v<version>-kids.<n>`).
- Both apps still build from the same tree:
  - ordinary Playtube: title id `PLTB00000`, data folder `/data/Playtube`, package `IV0001-PLTB00000_...pkg`;
  - Playtube Kids (`PLAYTUBE_KIDS=ON`): title id `PLTB00002`, data folder `/data/PlaytubeKids`, package
    `IV0001-PLTB00002_...pkg`, its own icon, its own updates and crash reports to this repository.
- `cmake/app_identity_test.cmake` checks the package/app identity at build time for both.

## Kids rules re-checked after the 1.7.1 merge

See `docs/SYNCING.md` §3 for the full list. This merge also added the new upstream features behind the same rules:

- Player gates: no like, dislike, save, subscribe, queue, comments, chat or channel in kids mode; **download** is
  gated too; `watchHistoryAllowed()` is always false in kids mode.
- Console library/local data: `rememberWatched()`, `followLocally()`, `noteSubscriptionsFeed()` and
  `refreshLocalNews()` refuse kids mode.
- Navigation: `makeTab()` and `makeSettingsPage()` redirect to the kids screens in kids mode, so Subscriptions,
  Channels, Library, Downloads and the ordinary Settings cannot open.
- Setup: `setupPageCount(true) == 2`; no Google account page and no home topics.
- Crash reports: `PLAYTUBE_KIDS` links to `kidseib/PlaytubePS4-kidsyoutube/issues/new`; upstream's question text is
  kept.
- Updates: `AppSession::updateUrl` points at this repository under `PLAYTUBE_KIDS`; the tag suffix
  (`v1.5.0-kids.1`) is not part of the version.
- Playback: kids streams/pages still use `WEB_KIDS`; the related rail uses `kidsNext()`; suggestions/queue do not
  open in kids mode; downloaded files are not used in kids mode.
- No account: the kids package never imports the other app's settings or sign-in; its settings/account files are in
  `/data/PlaytubeKids`.

## What was fixed

Upstream fixes brought in by the merge (all present in 1.4.0–1.7.1):

- Start crash `CE-34878-0` (signal 6, PS4 libc thread ids shared by threads; upstream 1.5.1, reported in upstream
  issues #14, #19, #29 on 1.4.3).
- WebP thumbnail memory corruption crash (upstream 1.4.3).
- Timeline seeking: Down selects the progress bar; Left / Right and left stick 2 s, L1 / R1 10 s, L2 / R2 chapters;
  held they go faster (upstream 1.7.0 / 1.7.1, upstream issues #23 / #24).
- Smaller fixes included in upstream 1.4.0–1.7.0 (settings cards, update banner/page state, white focus frame,
  dots, Arabic, playback speed/subtitles persistence).

Fork adaptations/fixes made with this sync:

- Restored the kids mode switch on the new "Home and videos" settings page.
- Hid Download in the kids player and refused `PlayerScreen::download()` in kids mode.
- Blocked the ordinary tabs and settings in kids mode in code, not only in the UI.
- Merged the kids related rail with upstream's timeline/suggestions focus levels and saved downloads path.
- Kept news/dots local data and subscription feed marking out of kids mode.

## Verification

Automated on Linux (this workspace, clang 18, linux-debug preset):

- Ordinary build (`cmake --preset linux-debug`, `PLTB00000`) passed with 0 compiler errors.
- `ctest --preset linux-debug --timeout 600`: **13/13 tests passed**. The unit test binary ran **661 test cases
  passed, 1 skipped, 72652 assertions passed**, including the new kids behavior test. All UI screenshot tests
  (`ui_gallery`, `ui_gallery_gl`, `ui_shell`, `ui_signed`, `ui_groups`, `ui_player`) passed.
- Kids configuration (`cmake -S . -B build/linux-kids -DCMAKE_BUILD_TYPE=Debug -DPLAYTUBE_KIDS=ON -DPLAYTUBE_TESTS=ON`)
  built completely, `ctest -R app_identity` passed (package and compiled identity agree on `Playtube Kids`,
  `PLTB00002`, `/data/PlaytubeKids`), and the kids unit cases passed in that build too.
- The build here needed a locally extracted toolchain because the VM had no cmake/clang/SDL packages; this does
  not change the source or CI configuration.

Not verified (needs a real GoldHEN PS4):

- Installing either PKG, launching both apps, package metadata on console, controller input (including the left
  stick and new timeline levels), real YouTube Kids streams/search/related rail, parent code, first-launch setup,
  crash report QR/link, update check against GitHub releases, and signed-in ordinary app behaviour.
- The PS4 build itself (`scripts/build-ps4.sh`) was not run here (no OpenOrbis/pacbrew toolchain or Docker).

## What the owner should test on the console

1. Install the new kids package (`PLTB00002`) beside Playtube. Launch both; check no start crash on 6.72/9.00/14.x.
2. Kids home/search/play: made-for-kids video plays; Down shows bar, Down again shows Related videos; Left/Right
   browse the rail, Cross plays the focused video, Up/Circle hides it; on the video Down selects the timeline and
   Left/Right seeks (2 s; L1/R1 10 s; L2/R2 chapters). No Download, Like, Save, Subscribe, Queue, Comments, Chat
   or Channel icon appears.
3. Open the parent gear (code if set): content setting changes reload the kids home; leaving kids mode returns to
   the ordinary app; no Subscriptions/Channels/Library/Downloads/Settings open while in kids mode.
4. Ordinary Playtube: settings six cards, update check in About, download a video and play it offline, seek on the
   timeline, signed-in/signed-out tabs as before.
5. If anything fails, send `/data/PlaytubeKids/playtube.log` (kids app) or `/data/Playtube/playtube.log` (ordinary
   app) and the crash report text from the console (`/data/PlaytubeKids/crash.txt` or the in-app report link).
