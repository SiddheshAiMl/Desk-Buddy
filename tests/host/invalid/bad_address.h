// expect: 0x3C or 0x3D
#define BUDDY_PROFILE broken
#include "../../../firmware/DeskBuddy/hardware.h"
namespace Hardware {
constexpr Profile broken = {.id = "broken", .i2c = {4, 5}, .display = {Driver::SSD1306, 0x36}};
}
#include "../../../firmware/DeskBuddy/profiles.h"
