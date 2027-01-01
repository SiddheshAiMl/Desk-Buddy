// Sample only, never compiled. Copy to hardware_local.h (ignored by Git) and
// keep ONE of the two options below.

// Option 1: a built-in profile.
// prototype, minimal, oled_only, one_light, multi_light or headless
#define BUDDY_PROFILE minimal

// Option 2: your own wiring.
// #define BUDDY_PROFILE custom
// namespace Hardware {
// constexpr Profile custom = {
//     .id = "my_desk",
//     .i2c = {4, 5},                          // SDA, SCL
//     .display = {Driver::SSD1306, 0x3c, 0},  // address, first-boot rotation
//     .touch = {7, true, Pull::Down},         // pin, active high, pull
//     .lights = {{"lamp", "Shelf lamp", 10, false, Role::Decorative}}};
// }

// Optional: leave the Blynk cloud client out of the build.
// #define BUDDY_BLYNK 0
