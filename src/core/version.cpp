#include "core/version.hpp"

namespace playtube::core {

const char* version() { return PLAYTUBE_VERSION; }

#ifdef PLAYTUBE_DEV
const char* appTitle() { return "Playtube Dev"; }
const char* appFolder() { return "PlaytubeDev"; }
const char* titleId() { return "PLTB00001"; }
#elif defined(PLAYTUBE_KIDS)
const char* appTitle() { return "Playtube Kids"; }
const char* appFolder() { return "PlaytubeKids"; }
const char* titleId() { return "PLTB00002"; }
#else
const char* appTitle() { return "Playtube"; }
const char* appFolder() { return "Playtube"; }
const char* titleId() { return "PLTB00000"; }
#endif

}  // namespace playtube::core
