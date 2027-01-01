#include "check.h"
#include "../../firmware/DeskBuddy/capabilities.h"
#include "../../firmware/DeskBuddy/profiles.h"
using namespace Hardware;
int main() {
  DeviceStatus s;
  s.firmware = "0.8";
  s.deviceId = "buddy-a1b2c3";
  s.display = State::Available;
  s.battery = State::Unavailable;
  s.enabled = 0b01;
  s.lit = 0b01;
  s.cloud = true;
  CHECK(describe<std::string>(one_light, s) ==
    R"({"api_version":1,"firmware":"0.8","device_id":"buddy-a1b2c3","hardware_profile":"one_light","board":"esp32c3-supermini","capabilities":{)"
    R"("display":{"state":"available","available":true,"driver":"ssd1306","width":128,"height":64},)"
    R"("touch":{"state":"configured","configured":true},)"
    R"("lighting":{"channels":[{"id":"heart","name":"Heart LED","role":"heart","output":"switch","state":"configured","enabled":true,"lit":true}]},)"
    R"("battery_monitor":{"state":"unavailable","available":false,"percent":null,"millivolts":null},)"
    R"("media_keys":{"available":true},"cloud":{"compiled":true}}})");

  DeviceStatus h;
  h.firmware = "0.8";
  h.deviceId = "buddy-000000";
  std::string bare = describe<std::string>(headless, h);
  CHECK(bare.find(R"("display":{"state":"disabled","available":false,"driver":null,"width":0,"height":0})") != std::string::npos);
  CHECK(bare.find(R"("touch":{"state":"disabled","configured":false})") != std::string::npos);
  CHECK(bare.find(R"("channels":[])") != std::string::npos);

  s.battery = State::Available;
  s.percent = 81;
  s.millivolts = 4012;
  CHECK(describe<std::string>(prototype, s).find(R"("percent":81,"millivolts":4012)") != std::string::npos);
  s.battery = State::Faulted;  // a stale reading must not look current
  CHECK(describe<std::string>(prototype, s).find(R"("percent":null,"millivolts":null)") != std::string::npos);
  std::string multi = describe<std::string>(multi_light, s);
  CHECK(multi.find(R"("id":"alert")") != std::string::npos && multi.find(R"("role":"notification")") != std::string::npos);

  DeviceStatus a = s, b = s;
  b.display = State::Faulted;
  CHECK(a.revision() != b.revision());
  b = s;
  b.battery = State::Available;
  CHECK(a.revision() != b.revision());
  return report("capabilities");
}
