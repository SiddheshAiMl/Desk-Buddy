// expect: not usable
#define BUDDY_PROFILE broken
#include "../../../firmware/DeskBuddy/hardware.h"
namespace Hardware {
constexpr Profile broken = {.id = "broken", .i2c = {4, 5}, .display = {Driver::SSD1306}, .lights = {{"a", "A", 18}}};
}
#include "../../../firmware/DeskBuddy/profiles.h"
