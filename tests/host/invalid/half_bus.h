// expect: SDA and SCL
#define BUDDY_PROFILE broken
#include "../../../firmware/DeskBuddy/hardware.h"
namespace Hardware {
constexpr Profile broken = {.id = "broken", .i2c = {4}, .display = {Driver::SSD1306}};
}
#include "../../../firmware/DeskBuddy/profiles.h"
