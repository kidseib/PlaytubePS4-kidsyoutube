# Synchronising with upstream Playtube

This repository is a fork of [LowganDev/PlaytubePS4](https://github.com/LowganDev/PlaytubePS4). `main` is the
authoritative development branch: upstream is merged **into** it, never the other way round, and `main` is never
rebased (a release tag points at one of its commits).

The kids work lives in ordinary source files next to the upstream code, behind `Settings::kidsMode` or the
`PLAYTUBE_KIDS` build option, so an upstream merge stays a merge rather than a rewrite.

## 1. Fetch and audit

```bash
git remote add upstream https://github.com/LowganDev/PlaytubePS4.git  # once
git fetch upstream --tags
git log --oneline main..upstream/main          # what is new upstream
git log --oneline upstream/main..main          # what is ours only
git diff --stat main upstream/main | tail -40  # the shape of the merge
```

Read upstream's `CHANGELOG.md` for the release being merged, then merge on a branch:

```bash
git checkout main && git pull
git checkout -b integration/upstream-<version>
git merge upstream/main --no-ff
```

`git status` lists the conflicts. The merge is finished only when `grep -rn '<<<<<<<' --exclude-dir=.git .` is empty.

## 2. The conflicts that come back

These files have conflicted on every merge so far. Resolve them the same way each time:

| File | What to keep |
| --- | --- |
| `CHANGELOG.md` | upstream's entries, then this fork's own entry for the release (kids first, upstream changes marked) |
| `CMakeLists.txt` | upstream's sources/options **and** `PLAYTUBE_KIDS`, `cmake/app_identity.cmake` and the kids sources; bump the version here and in the new CHANGELOG entry together |
| `README.md` | the kids title and sections, the latest language count, and upstream's ordinary-app notes |
| `scripts/build-ps4.sh` | every option: `PLAYTUBE_KIDS`, `PLAYTUBE_START_LOOP`, upstream's test options |
| `THIRD_PARTY_LICENSES` | upstream's (it describes the actual PS4 patches); add any licence this fork adds |
| `src/platform/events.*`, `sdl_platform.cpp` | one left-stick translator: upstream's thresholds and diagonal rule, plus the reversal handling and `takePending()` (see the tests) |
| `src/youtube/parse.hpp` | upstream's new parsers **and** the three `parseKids*` declarations |
| `src/app/shell/player_screen.cpp` | the `PlayerGates` calls, never raw `signedIn`/`channel` checks; the kids related rail level next to the upstream suggestions/timeline levels; downloads never in kids mode |
| `src/app/shell/screens.hpp` | upstream's `SettingsPage` declarations **and** `KidsTab` / `makeKids` / `openKids` |
| `src/app/shell/settings_screen.cpp` | upstream's six category pages **and** the kids mode row (in Home and videos) |
| `src/app/shell/setup_screen.cpp` | the kids app's two-page setup (`app/kids.cpp`'s `setupPageCount` family) |
| `tests/support/shell_harness.hpp` | the fork's `until()` helper **and** upstream's test helpers |
| `tests/unit/crash_report_test.cpp` | the fork's tracker URL under `PLAYTUBE_KIDS` **and** upstream's report assertions |
| `tests/unit/settings_categories_test.cpp` | add `kids.mode` to the rows expected on the settings pages |
| `tests/ui/shell.script` | count the settings rows again (focus starts on Accent): the licences row is the last one |
| `tests/ui/references/**` | only the screens that legitimately changed; regenerate with `scripts/update-ui-refs.sh` and look at the images |

Binary reference screenshots cannot be merged: take the intended one or regenerate it, then review it.

## 3. Re-apply the kids rules after every merge

Upstream adds features that assume an ordinary YouTube account. Each of these must stay true; the tests in
`tests/unit/kids_behavior_test.cpp` check most of them:

1. **Gates**: `playerGates()` in `src/app/kids.cpp` returns no like/dislike/save/subscribe/queue/comments/chat/channel
   in kids mode, and `watchHistoryAllowed()` is always false there. New account actions go through the gates.
2. **Console library and local data**: `AppSession::rememberWatched()`, `followLocally()`, `noteSubscriptionsFeed()`
   and `refreshLocalNews()` do nothing in kids mode. Any new local-data feature (history, subscriptions, playlists,
   "continue watching", downloads, news dots) must be refused the same way. Downloads are hidden by
   `PlayerGates::download` and refused by `PlayerScreen::download()`. `makeTab()` and `makeSettingsPage()` redirect
   to `makeKids()` in kids mode, so no ordinary tab (Subscriptions, Channels, Library, Downloads, Settings) is
   reachable.
3. **Setup**: the kids app has no Google account page and no home topics; `setupPageCount(true) == 2` and the next
   step after the language is the choices page.
4. **Crash reports** go to this repository (`kidseib/PlaytubePS4-kidsyoutube`), never to upstream's tracker.
5. **Updates** come from this repository's releases (`AppSession::updateUrl` under `PLAYTUBE_KIDS`), and a release
   tag's suffix (`v1.4.0-kids.1`) is not part of the version.
6. **Identity**: `PLTB00002`, `/data/PlaytubeKids`, its own icon; `cmake/app_identity_test.cmake` fails the build
   if a package's metadata and the app disagree.
7. **Playback**: the kids player asks `WEB_KIDS` for the home, search, next and streams (then the embedded player,
   then the ordinary chain); the related rail uses `kidsNext()`. New playback paths (resume, autoplay, queue,
   suggestions, downloaded files) must not reach the ordinary feeds in kids mode. Down from the bar's row opens the
   kids related rail, never the ordinary suggestions. Timeline focus (upstream 1.7.0) stays available in kids mode.
8. **No account**: the kids app never signs in, never imports the other app's sign-in, and never exposes
   subscriptions, history, comments, likes or chat, even when the package's settings are copied around.

## 4. Build and test both apps

```bash
cmake --preset linux-debug && cmake --build --preset linux-debug -j"$(nproc)"
ctest --preset linux-debug --timeout 600

# the kids configuration compiles and its identity is the kids one
cmake -S . -B build/linux-kids -DCMAKE_BUILD_TYPE=Debug -DPLAYTUBE_KIDS=ON -DPLAYTUBE_TESTS=ON
cmake --build build/linux-kids -j"$(nproc)"
(cd build/linux-kids && ctest -R app_identity --output-on-failure)
```

CI does the same, plus the ASan preset, the fuzzer targets and both PS4 packages (`ci.yml`).

## 5. Release

1. Bump `project(Playtube VERSION …)` in `CMakeLists.txt` and write the `CHANGELOG.md` entry.
2. Update the README where it names versions, sizes or behaviour.
3. Commit on `main`, then tag: `v<version>-kids.<n>` (for example `v1.4.0-kids.1`). The release workflow
   builds both PS4 packages on the tag, prints and attaches `SHA256SUMS`, and creates the GitHub release with the
   changelog section as its notes.
4. Say in the release notes what was verified automatically (builds, tests, package metadata) and what still needs
   a console (a real GoldHEN PS4: install, controller, playback, sign-in-free operation).
