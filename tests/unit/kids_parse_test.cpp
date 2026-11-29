#include <doctest/doctest.h>

#include <string>

#include "support/files.hpp"
#include "youtube/parse.hpp"

using namespace playtube;
using namespace playtube::youtube;

namespace {

std::string fixture(const char* name) { return test::readFixture(std::string("youtube/") + name); }

bool https(const std::string& url) { return url.rfind("https://", 0) == 0; }

}  // namespace

TEST_CASE("kids home: its categories, the videos they carry and the params that ask for the rest") {
    const auto home = parseKidsHome(fixture("kids_home.json"));
    REQUIRE(home.ok());
    REQUIRE(home.value().shelves.size() == 4);
    const KidsShelf& shows = home.value().shelves[0];
    CHECK(shows.title == "Shows");
    CHECK_FALSE(shows.params.empty());
    REQUIRE(shows.videos.items.size() >= 6);
    bool playlist = false;
    for (const Video& video : shows.videos.items) {
        CHECK_FALSE(video.id.empty());
        CHECK_FALSE(video.title.empty());
        CHECK(https(video.thumbnail));
        playlist = playlist || video.playlist;
    }
    CHECK(playlist);  // a show opens as the playlist it is
    // the other categories come without videos: their params ask for them
    for (std::size_t i = 1; i < home.value().shelves.size(); ++i) {
        CHECK_FALSE(home.value().shelves[i].title.empty());
        CHECK_FALSE(home.value().shelves[i].params.empty());
        CHECK(home.value().shelves[i].videos.items.empty());
    }
}

TEST_CASE("kids home flattened: every video of every category, once") {
    const auto page = parseKidsTiles(fixture("kids_home.json"));
    REQUIRE(page.ok());
    REQUIRE_FALSE(page.value().items.empty());
    for (std::size_t i = 0; i < page.value().items.size(); ++i) {
        for (std::size_t j = i + 1; j < page.value().items.size(); ++j) {
            CHECK(page.value().items[i].id != page.value().items[j].id);
        }
    }
}

TEST_CASE("kids search: videos, a channel, and the next page") {
    const auto page = parseKidsSearch(fixture("kids_search.json"));
    REQUIRE(page.ok());
    REQUIRE(page.value().items.size() >= 5);
    const Video& first = page.value().items[0];
    CHECK(first.id == "9qShcQMq1cA");
    CHECK(first.title.find("Peppa") != std::string::npos);
    CHECK(https(first.thumbnail));
    CHECK_FALSE(first.channelName.empty());
    bool channel = false;
    for (const Video& video : page.value().items) {
        channel = channel || video.isChannel;
        if (!video.isChannel) {
            CHECK(https(video.thumbnail));
        }
    }
    CHECK(channel);  // a creator's channel is offered beside the videos
    CHECK_FALSE(page.value().continuation.empty());
}

TEST_CASE("kids next: the related videos, and nothing of the adult page (no comments, no live chat)") {
    const auto next = parseNext(fixture("kids_next.json"));
    REQUIRE(next.ok());
    REQUIRE(next.value().related.size() >= 4);
    for (const Video& video : next.value().related) {
        CHECK_FALSE(video.id.empty());
        CHECK(https(video.thumbnail));
    }
    CHECK(next.value().commentsContinuation.empty());
    CHECK(next.value().liveChat.empty());
}
