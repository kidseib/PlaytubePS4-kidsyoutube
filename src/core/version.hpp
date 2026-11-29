#pragma once

namespace playtube::core {

// Version of this build ("major.minor.patch"), from the CMake project version.
const char* version();

// The app's identity: a build other than the release app (PLAYTUBE_DEV, PLAYTUBE_KIDS) is installed beside it and
// never shares its title id or data folder.
const char* appTitle();   // "Playtube", "Playtube Dev" or "Playtube Kids"
const char* appFolder();  // data folder name: "Playtube", "PlaytubeDev" or "PlaytubeKids"
const char* titleId();    // "PLTB00000", "PLTB00001" or "PLTB00002"

}  // namespace playtube::core
