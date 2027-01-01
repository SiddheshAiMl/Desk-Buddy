#pragma once
#include "hardware.h"
// Pick one with #define BUDDY_PROFILE in an ignored hardware_local.h, or define
// your own there. hardware_example.h shows both.
namespace Hardware {
constexpr Light heartLed = {"heart", "Heart LED", 3, true, Role::Heart};
constexpr Light colourLed = {"colour", "Colour LED", 6, true, Role::Ambient};

constexpr Profile prototype = {
    .id = "prototype", .i2c = {4, 5}, .display = {Driver::SSD1306},
    .touch = {7}, .batteryGauge = true, .lights = {heartLed, colourLed}};
constexpr Profile minimal = {
    .id = "minimal", .i2c = {4, 5}, .display = {Driver::SSD1306}, .touch = {7}};
constexpr Profile oled_only = {
    .id = "oled_only", .i2c = {4, 5}, .display = {Driver::SSD1306}};
constexpr Profile one_light = {
    .id = "one_light", .i2c = {4, 5}, .display = {Driver::SSD1306},
    .touch = {7}, .lights = {heartLed}};
constexpr Profile multi_light = {
    .id = "multi_light", .i2c = {4, 5}, .display = {Driver::SSD1306}, .touch = {7},
    .lights = {heartLed, colourLed,
               {"focus", "Focus LED", 10, true, Role::Focus},
               {"alert", "Alert LED", 1, true, Role::Notification}}};
constexpr Profile headless = {.id = "headless"};
}  // namespace Hardware

#if __has_include("hardware_local.h")
#include "hardware_local.h"
#endif
#ifndef BUDDY_PROFILE
#define BUDDY_PROFILE prototype
#endif
#ifndef BUDDY_BLYNK
#define BUDDY_BLYNK 1
#endif

namespace Hardware {
constexpr const Profile &board = BUDDY_PROFILE;
static_assert(pinsUsable(board), "A pin in this profile is not usable. Choose from 0, 1, 3-7, 10, 20, 21");
static_assert(pinsUnique(board), "A pin in this profile is used twice");
static_assert(busComplete(board), "A display or battery gauge needs both SDA and SCL");
static_assert(displaySupported(board), "SSD1306 address must be 0x3C or 0x3D and rotation 0-3");
static_assert(lightsNamed(board), "Each light needs a pin, a unique id (a-z 0-9 _ -) and a plain name, with no gaps");
}  // namespace Hardware
