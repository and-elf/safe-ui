#include <safe-ui/safe_ui.hpp>
#include <gtest/gtest.h>

struct Config {
    uint8_t brightness;
    uint16_t timeout;
    bool logging;
};

static Config config_instance;

using namespace safe_ui;

TEST(ParamAccess, WriteAndReadUint8) {
    config_instance.brightness = 10;
    auto item = param("Brightness", &Config::brightness, ParamRange{0,100,5});
    write_member<uint8_t>(&config_instance, item.offset, uint8_t(55));
    EXPECT_EQ(config_instance.brightness, 55);
    uint8_t v = read_member<uint8_t>(&config_instance, item.offset);
    EXPECT_EQ(v, 55);
}

TEST(ParamAccess, WriteUint16) {
    config_instance.timeout = 1000;
    auto item = param("Timeout", &Config::timeout, ParamRange{0,5000,100});
    write_member<uint16_t>(&config_instance, item.offset, uint16_t(4096));
    EXPECT_EQ(config_instance.timeout, 4096);
    uint16_t v = read_member<uint16_t>(&config_instance, item.offset);
    EXPECT_EQ(v, 4096);
}

TEST(ParamAccess, BoolParam) {
    config_instance.logging = false;
    auto item = param("Logging", &Config::logging);
    write_member<bool>(&config_instance, item.offset, true);
    EXPECT_TRUE(config_instance.logging);
    bool v = read_member<bool>(&config_instance, item.offset);
    EXPECT_TRUE(v);
}
