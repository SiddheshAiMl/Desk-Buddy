#include "nimble/nimble/host/include/host/ble_gatt.h"

// Only the main loop draws. Bluetooth callbacks hand over a bounded copy.
struct PeerName {
  uint16_t handle;
  char text[33];
};
QueueHandle_t peerResults;
struct Banner {
  String kind;
  String device;
};
Banner banners[5];
unsigned firstBanner = 0, bannerCount = 0;
uint32_t bannerStart;
String cleanLabel(String name) {
  name = name.substring(0, 32);
  for (int i = 0; i < name.length(); i++)
    if (uint8_t(name[i]) < 32 || uint8_t(name[i]) > 126) name.setCharAt(i, ' ');
  name.trim();
  return name;
}
void announce(String kind, String device) {
  if (!v[39] || bannerCount == 5) return;
  if (!bannerCount) bannerStart = millis();
  banners[(firstBanner + bannerCount++) % 5] = {kind, device};
  Serial.printf("OLED notice %s connected (%u chars)\n", kind.c_str(),
                unsigned(device.length()));
}
bool showingBanner(uint32_t now) {
  if (bannerCount && now - bannerStart >= 4200) {
    firstBanner = (firstBanner + 1) % 5;
    bannerCount--;
    bannerStart = now;
  }
  return bannerCount > 0;
}
int readPeerName(uint16_t handle, const ble_gatt_error* error,
                 ble_gatt_attr* attr, void*) {
  if (error->status || !attr || !attr->om) return 0;
  PeerName result = {handle, {}};
  int size = min(32, int(OS_MBUF_PKTLEN(attr->om)));
  if (size > 0 && !os_mbuf_copydata(attr->om, 0, size, result.text))
    xQueueSend(peerResults, &result, 0);
  return 0;
}
void monitorBluetooth(uint32_t now) {
  static uint16_t active = 0xffff;
  static uint32_t started;
  static bool queried, announced;
  if (!v[18]) {
    active = 0xffff;
    return;
  }
  auto peer = NimBLEDevice::getServer()->getPeerInfo(uint8_t(0));
  uint16_t handle = peer.getConnHandle();
  if (handle != active) {
    active = handle;
    started = now;
    queried = announced = false;
    xQueueReset(peerResults);
  }
  if (announced) return;
  if (!queried && now - started >= 1200) {
    static const NimBLEUUID nameId(uint16_t(0x2a00));
    ble_gattc_read_by_uuid(handle, 1, 0xffff, nameId.getBase(), readPeerName,
                           nullptr);
    queried = true;
  }
  String id = peer.getIdAddress().toString().c_str();
  id.replace(":", "");
  String name;
  PeerName result;
  if (xQueueReceive(peerResults, &result, 0) && result.handle == handle)
    name = cleanLabel(result.text);
  if (!name.length() && now - started < 3500) return;
  String alias = prefs.getString(("bt" + id).c_str(), "");
  if (alias.length()) name = alias;
  if (!name.length()) name = "Device " + id.substring(8);
  announce("BLE", name);
  announced = true;
}
void labelPeer(String name) {
  if (!v[18]) return;
  String id = NimBLEDevice::getServer()
                  ->getPeerInfo(uint8_t(0))
                  .getIdAddress()
                  .toString()
                  .c_str();
  id.replace(":", "");
  name = cleanLabel(name);
  prefs.putString(("bt" + id).c_str(), name);
  if (name.length()) announce("BLE", name);
}
