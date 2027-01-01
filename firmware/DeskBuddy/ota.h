#pragma once
#include <esp_ota_ops.h>
#include <mbedtls/pk.h>
#include <mbedtls/sha256.h>
#if __has_include("ota_key.h")
#include "ota_key.h"
#else
const unsigned char otaPublicKey[] = {0};  // USB-only build
#endif

// One request at a time on WebServer. Check the owner's signature before
// erasing the inactive slot, then hash every app byte as it arrives.
namespace Firmware {
constexpr int headerSize = 116;
uint8_t header[headerSize];
const esp_partition_t *slot;
esp_ota_handle_t handle;
mbedtls_sha256_context sha;
size_t expected, written;
bool accepting, complete, writing;

bool enabled() {
  return sizeof(otaPublicKey) > 1 && esp_ota_get_next_update_partition(nullptr);
}
void reset() {
  if (writing) esp_ota_abort(handle);
  mbedtls_sha256_free(&sha);
  accepting = complete = writing = false;
  expected = written = 0;
}
bool begin(const uint8_t *data, size_t n) {
  BurstClock fullSpeed;
  if (n < headerSize || memcmp(data, "DB04", 4)) return false;
  memcpy(header, data, headerSize);
  uint32_t size;
  memcpy(&size, header + 4, 4);
  slot = esp_ota_get_next_update_partition(nullptr);
  if (!slot || size < 1024 || size > slot->size || header[40] > 72) return false;
  mbedtls_pk_context key;
  mbedtls_pk_init(&key);
  bool valid = mbedtls_pk_parse_public_key(&key, otaPublicKey, sizeof otaPublicKey) == 0 &&
               mbedtls_pk_verify(&key, MBEDTLS_MD_SHA256, header + 8, 32,
                                 header + 41, header[40]) == 0;
  mbedtls_pk_free(&key);
  if (!valid || esp_ota_begin(slot, size, &handle) != ESP_OK) return false;
  writing = true;
  expected = size;
  mbedtls_sha256_init(&sha);
  return mbedtls_sha256_starts(&sha, 0) == 0;
}
void upload() {
  HTTPUpload &file = web.upload();
  if (file.status == UPLOAD_FILE_START) {
    reset();
    accepting = enabled() && !v[29] && file.name == "firmware" &&
                web.hasHeader("X-Buddy") && signedIn();
  } else if (file.status == UPLOAD_FILE_ABORTED) {
    reset();
  } else if (accepting && file.status == UPLOAD_FILE_WRITE) {
    const uint8_t *data = file.buf;
    size_t n = file.currentSize;
    if (!writing) {
      if (!begin(data, n)) return reset();
      data += headerSize;
      n -= headerSize;
    }
    if (n > expected - written || mbedtls_sha256_update(&sha, data, n) ||
        (n && esp_ota_write(handle, data, n) != ESP_OK)) return reset();
    written += n;
    if (screen && v[39] && (written / 65536 != (written - n) / 65536 || written == expected)) {
      oled.clearDisplay();
      oled.setTextColor(1);
      int mid = oled.height() / 2;
      lineAt("Updating", mid - 20);
      lineAt(String(100 * written / expected) + "%", mid - 3, 2);
      lineAt("Keep power", mid + 19);
      Refresh::valid = false; // restore the whole display if upload aborts
      oled.display();
    }
  } else if (accepting && file.status == UPLOAD_FILE_END) {
    uint8_t digest[32];
    if (!writing || expected != written || mbedtls_sha256_finish(&sha, digest) ||
        memcmp(digest, header + 8, 32)) return reset();
    writing = accepting = false;
    BurstClock fullSpeed;
    complete = esp_ota_end(handle) == ESP_OK;
  }
}
void finish() {
  if (!authorized()) return reset();
  bool ok = complete && !v[29] && esp_ota_set_boot_partition(slot) == ESP_OK;
  reset();
  if (!ok) {
    web.send(400, "text/plain", "Check the signed update file and stop any timer.");
    return;
  }
  web.send(200, "text/plain", "Restarting");
  delay(500);
  ESP.restart();
}
}  // namespace Firmware
