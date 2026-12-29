// The newest release as read from GitHub's redirect, and the timing of the check.
#include <unity.h>

#include "../../main/ReleaseCheck.h"

namespace {

void test_redirect_names_the_release(void) {
    auto r = releaseFromLocation("https://github.com/Emkraan/homeassistant-espresense/releases/download/v5.0.1-emkraan.10/esp32.bin");
    TEST_ASSERT_EQUAL_STRING("v5.0.1-emkraan.10", r.tag.c_str());
    TEST_ASSERT_EQUAL_STRING("https://github.com/Emkraan/homeassistant-espresense/releases/tag/v5.0.1-emkraan.10", r.url.c_str());
}

void test_other_addresses_name_no_release(void) {
    for (auto location : {"", "https://github.com/login", "https://espresense.com/artifacts/download/runs/123/esp32.bin",
                          "https://github.com/x/y/releases/download/", "https://github.com/x/y/releases/download/v1",
                          "https://github.com/x/y/releases/download//esp32.bin", "http://github.com/x/y/releases/download/v1/esp32.bin"}) {
        auto r = releaseFromLocation(location);
        TEST_ASSERT_EQUAL_STRING("", r.tag.c_str());
        TEST_ASSERT_EQUAL_STRING("", r.url.c_str());
    }
}

void test_first_check_then_the_interval(void) {
    TEST_ASSERT_FALSE(releaseCheckDue(120000, 0, 120000, 3600000));
    TEST_ASSERT_TRUE(releaseCheckDue(120001, 0, 120000, 3600000));
    TEST_ASSERT_FALSE(releaseCheckDue(3720001, 120001, 120000, 3600000));
    TEST_ASSERT_TRUE(releaseCheckDue(3720002, 120001, 120000, 3600000));
}

}  // namespace

int main(int, char **) {
    UNITY_BEGIN();
    RUN_TEST(test_redirect_names_the_release);
    RUN_TEST(test_other_addresses_name_no_release);
    RUN_TEST(test_first_check_then_the_interval);
    return UNITY_END();
}
