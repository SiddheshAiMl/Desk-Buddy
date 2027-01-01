#include "profiles.h"
#if __has_include("secrets.h")
#include "secrets.h"
#else
#include "example.h"
#endif
#include <WiFi.h>
#include <ESPmDNS.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include "cloud.h"
#include <NimBLEHIDDevice.h>
#include <NimBLEDevice.h>
#include <Preferences.h>
#include <WebServer.h>
#include "buddy.h"
