#include <doctest/doctest.h>

#include <string>

#include "core/version.hpp"

TEST_CASE("version matches the CMake project version") {
    // one version: project(Playtube VERSION …) in CMakeLists.txt (the PS4 package's APP_VER is its "XX.YY")
    CHECK(std::string(playtube::core::version()) == PLAYTUBE_PROJECT_VERSION);
}

TEST_CASE("the package's content id is built from the title id the package is made with") {
    // the same two values cmake/app_identity.cmake writes into param.sfo and into the pkg's name
    const std::string id = playtube::core::titleId();
    CHECK(std::string(playtube::core::contentId()) == "IV0001-" + id + "_00-" + id + "0100000");
}

TEST_CASE("the development app and the kids app never use the release app's id or folder") {
#ifdef PLAYTUBE_DEV
    CHECK(std::string(playtube::core::titleId()) == "PLTB00001");
    CHECK(std::string(playtube::core::appFolder()) == "PlaytubeDev");
    CHECK(std::string(playtube::core::appTitle()) == "Playtube Dev");
#elif defined(PLAYTUBE_KIDS)
    // installed beside the release app (PLTB00000): its own package, its own data folder, nothing shared
    CHECK(std::string(playtube::core::titleId()) == "PLTB00002");
    CHECK(std::string(playtube::core::appFolder()) == "PlaytubeKids");
    CHECK(std::string(playtube::core::appTitle()) == "Playtube Kids");
#else
    CHECK(std::string(playtube::core::titleId()) == "PLTB00000");
    CHECK(std::string(playtube::core::appFolder()) == "Playtube");
    CHECK(std::string(playtube::core::appTitle()) == "Playtube");
#endif
}
