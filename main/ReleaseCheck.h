#pragma once

#include <string>

// What the redirect of the "latest release" download says, and when to ask for it. Kept apart
// from Updater.cpp so it can be tested without hardware.
//
// GitHub answers a request for .../releases/latest/download/esp32.bin with a redirect to
// .../releases/download/<tag>/esp32.bin, so one HEAD request names the newest release.

struct Release {
    std::string tag;  // empty when the address names no release
    std::string url;  // the page of the release
};

inline Release releaseFromLocation(const std::string &location) {
    static const std::string marker = "/releases/download/";
    auto const at = location.find(marker);
    if (location.compare(0, 8, "https://") != 0 || at == std::string::npos) return {};
    auto const start = at + marker.size();
    auto const end = location.find('/', start);
    if (end == std::string::npos || end == start) return {};
    auto const tag = location.substr(start, end - start);
    return {tag, location.substr(0, at) + "/releases/tag/" + tag};
}

// `last` is 0 until the first check.
inline bool releaseCheckDue(unsigned long now, unsigned long last, unsigned long first, unsigned long interval) {
    return last == 0 ? now > first : now - last > interval;
}
