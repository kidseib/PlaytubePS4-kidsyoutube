#pragma once

namespace playtube::core {

// Version of this build ("major.minor.patch"), from the CMake project version.
const char* version();

// The app's identity, from cmake/app_identity.cmake: a build other than the release app (PLAYTUBE_DEV, PLAYTUBE_KIDS)
// is installed beside it and never shares its title id, content id or data folder. These are the same values the
// package is built with (param.sfo's TITLE, TITLE_ID and CONTENT_ID), not a copy.
const char* appTitle();    // "Playtube", "Playtube Dev" or "Playtube Kids"
const char* appFolder();   // data folder name: "Playtube", "PlaytubeDev" or "PlaytubeKids"
const char* titleId();     // "PLTB00000", "PLTB00001" or "PLTB00002"
const char* contentId();   // "IV0001-<title id>_00-<title id>0100000", the package's CONTENT_ID

}  // namespace playtube::core
