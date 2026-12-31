#include "secrets.h"


/************************************************************
                  DESK BUDDY - FINAL FIRMWARE
 ESP32-C3 SuperMini | SSD1306 | TTP223 | Blynk IoT
************************************************************/



#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

// ---------------- WIFI ----------------


// ---------------- PIN CONFIGURATION ----------------

#define OLED_SDA       4
#define OLED_SCL       5
#define TOUCH_PIN      7

#define RGB_PIN        6
#define HEART_PIN      3

#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_ADDRESS   0x3C

// RGB_PIN drives a 2-pin LED through a resistor.
// HEART_PIN drives an external logic-level MOSFET.
// Both outputs are active HIGH.

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// ---------------- ENUMS ----------------

enum Mood {
  NEUTRAL = 0,
  HAPPY,
  SURPRISED,
  GRUMPY,
  SLEEPY
};

enum Page {
  FACE_PAGE = 0,
  CLOCK_PAGE,
  MESSAGE_PAGE,
  STATUS_PAGE
};

// ---------------- STATE ----------------

bool autoMode = true;
bool sleeping = false;

bool rgbManual = false;
bool heartManual = false;

bool animationsEnabled = true;
bool invertedScreen = false;
bool blinking = false;

bool rgbOutput = false;
bool heartOutput = false;

Mood autoMood = NEUTRAL;
Mood manualMood = NEUTRAL;

uint8_t brightness = 200;
uint8_t rotation = 2;
uint8_t page = FACE_PAGE;
uint8_t eyeStyle = 0;

char customMessage[64] = "HELLO THERE!";

// ---------------- TIMERS ----------------

unsigned long touchStart = 0;
unsigned long lastRender = 0;
unsigned long moodStart = 0;

unsigned long nextBlink = 0;
unsigned long blinkEnd = 0;
unsigned long nextMood = 0;

unsigned long lastWiFiAttempt = 0;
unsigned long lastBlynkAttempt = 0;

bool previousTouch = false;
bool ntpStarted = false;

// ====================================================
// NETWORK
// ====================================================

void connectWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Blynk.config(BLYNK_AUTH_TOKEN);

  lastWiFiAttempt = millis();
}

void serviceNetwork() {

  unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {

    if (now - lastWiFiAttempt >= 15000) {

      lastWiFiAttempt = now;

      WiFi.reconnect();
      Serial.println("WiFi reconnecting...");
    }

    return;
  }

  if (!ntpStarted) {

    // Indian Standard Time UTC +5:30

    configTime(
      19800,
      0,
      "pool.ntp.org",
      "time.google.com"
    );

    ntpStarted = true;
  }

  if (!Blynk.connected() &&
      now - lastBlynkAttempt >= 10000) {

    lastBlynkAttempt = now;

    Blynk.connect(500);
  }

  if (Blynk.connected()) {
    Blynk.run();
  }
}

// ====================================================
// LIGHT CONTROL
// ====================================================

void updateLights() {

  rgbOutput = false;
  heartOutput = false;

  if (!sleeping) {

    if (autoMode) {

      switch (autoMood) {

        case NEUTRAL:
          heartOutput = true;
          break;

        case HAPPY:
          rgbOutput = true;
          heartOutput = true;
          break;

        case SURPRISED:
          heartOutput = true;
          rgbOutput = ((millis() / 250) % 2 == 0);
          break;

        case GRUMPY:
          rgbOutput = true;
          break;

        case SLEEPY:
          break;
      }

    } else {

      rgbOutput = rgbManual;
      heartOutput = heartManual;
    }
  }

  digitalWrite(RGB_PIN, rgbOutput ? HIGH : LOW);
  digitalWrite(HEART_PIN, heartOutput ? HIGH : LOW);
}

// ====================================================
// FACE DRAWING
// ====================================================

void drawNeutral() {

  if (eyeStyle == 0) {

    display.fillRoundRect(18, 16, 39, 34, 12, WHITE);
    display.fillRoundRect(71, 16, 39, 34, 12, WHITE);

  } else if (eyeStyle == 1) {

    display.fillRect(20, 18, 35, 30, WHITE);
    display.fillRect(73, 18, 35, 30, WHITE);

  } else {

    display.fillCircle(38, 32, 17, WHITE);
    display.fillCircle(91, 32, 17, WHITE);
  }

  display.fillCircle(38, 33, 8, BLACK);
  display.fillCircle(91, 33, 8, BLACK);
}

void drawHappy() {

  display.drawLine(18, 35, 37, 20, WHITE);
  display.drawLine(37, 20, 56, 35, WHITE);

  display.drawLine(72, 35, 91, 20, WHITE);
  display.drawLine(91, 20, 110, 35, WHITE);

  display.drawLine(50, 48, 59, 52, WHITE);
  display.drawLine(59, 52, 69, 48, WHITE);
}

void drawSurprised() {

  display.drawCircle(38, 32, 17, WHITE);
  display.drawCircle(91, 32, 17, WHITE);

  display.fillCircle(38, 32, 6, WHITE);
  display.fillCircle(91, 32, 6, WHITE);
}

void drawGrumpy() {

  display.fillRoundRect(18, 26, 39, 24, 8, WHITE);
  display.fillRoundRect(71, 26, 39, 24, 8, WHITE);

  display.drawLine(17, 15, 56, 29, BLACK);
  display.drawLine(72, 29, 111, 15, BLACK);

  display.fillCircle(38, 38, 5, BLACK);
  display.fillCircle(91, 38, 5, BLACK);
}

void drawSleepy() {

  display.drawLine(20, 34, 55, 34, WHITE);
  display.drawLine(73, 34, 108, 34, WHITE);
}

void drawFace() {

  Mood mood = autoMode ? autoMood : manualMood;

  if (sleeping || mood == SLEEPY || blinking) {
    drawSleepy();
    return;
  }

  switch (mood) {

    case NEUTRAL:
      drawNeutral();
      break;

    case HAPPY:
      drawHappy();
      break;

    case SURPRISED:
      drawSurprised();
      break;

    case GRUMPY:
      drawGrumpy();
      break;

    default:
      drawSleepy();
      break;
  }
}

// ====================================================
// DISPLAY PAGES
// ====================================================

void drawFacePage() {

  Mood mood = autoMode ? autoMood : manualMood;

  drawFace();

  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(35, 56);

  switch (mood) {

    case NEUTRAL:
      display.print("DESK BUDDY");
      break;

    case HAPPY:
      display.print("HAPPY :)");
      break;

    case SURPRISED:
      display.print("WOW!");
      break;

    case GRUMPY:
      display.print("GRUMPY");
      break;

    case SLEEPY:
      display.print("SLEEPY");
      break;
  }
}

void drawClockPage() {

  time_t now = time(nullptr);

  display.setTextColor(WHITE);

  if (now < 1700000000) {

    display.setTextSize(1);
    display.setCursor(22, 30);
    display.print("SYNCING CLOCK...");
    return;
  }

  struct tm timeInfo;
  localtime_r(&now, &timeInfo);

  char timeText[16];
  char dateText[20];

  strftime(timeText, sizeof(timeText), "%H:%M:%S", &timeInfo);
  strftime(dateText, sizeof(dateText), "%d-%m-%Y", &timeInfo);

  display.setTextSize(2);
  display.setCursor(17, 20);
  display.print(timeText);

  display.setTextSize(1);
  display.setCursor(35, 48);
  display.print(dateText);
}

void drawMessagePage() {

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.println("CUSTOM MESSAGE");

  display.drawLine(0, 10, 127, 10, WHITE);

  display.setCursor(0, 18);
  display.setTextWrap(true);
  display.print(customMessage);
  display.setTextWrap(false);
}

void drawStatusPage() {

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.println("DESK BUDDY STATUS");

  display.setCursor(0, 14);
  display.print("WiFi: ");
  display.println(WiFi.status() == WL_CONNECTED ? "ON" : "OFF");

  display.setCursor(0, 25);
  display.print("Blynk: ");
  display.println(Blynk.connected() ? "ON" : "OFF");

  display.setCursor(0, 36);
  display.print("Mode: ");
  display.println(autoMode ? "AUTO" : "MANUAL");

  display.setCursor(0, 47);
  display.print("RGB: ");
  display.print(rgbOutput ? "ON" : "OFF");

  display.setCursor(70, 47);
  display.print("Heart: ");
  display.print(heartOutput ? "ON" : "OFF");
}

void renderDisplay() {

  display.clearDisplay();

  if (sleeping) {

    drawSleepy();

    display.setTextSize(1);
    display.setCursor(105, 3);
    display.print("zZ");

    display.setCursor(35, 55);
    display.print("SLEEPING");

  } else {

    switch (page) {

      case FACE_PAGE:
        drawFacePage();
        break;

      case CLOCK_PAGE:
        drawClockPage();
        break;

      case MESSAGE_PAGE:
        drawMessagePage();
        break;

      case STATUS_PAGE:
        drawStatusPage();
        break;
    }
  }

  display.display();
}

// ====================================================
// DISPLAY SETTINGS
// ====================================================

void applyBrightness() {

  display.ssd1306_command(0x81);
  display.ssd1306_command(brightness);
}

void applyRotation(uint8_t value) {

  rotation = value == 2 ? 2 : 0;
  display.setRotation(rotation);
}

// ====================================================
// PERSONALITY
// ====================================================

void setAutoMood(Mood mood) {

  autoMood = mood;
  moodStart = millis();

  updateLights();
}

void updatePersonality() {

  unsigned long now = millis();

  if (sleeping || !autoMode || !animationsEnabled) {
    return;
  }

  if (autoMood != NEUTRAL &&
      now - moodStart >= 3000) {

    setAutoMood(NEUTRAL);
  }

  if (autoMood == NEUTRAL && now >= nextMood) {

    int value = random(1, 4);

    setAutoMood((Mood)value);

    nextMood = now + random(20000, 45000);
  }
}

// ====================================================
// BLINK ANIMATION
// ====================================================

void updateBlink() {

  unsigned long now = millis();

  if (!animationsEnabled || sleeping) {

    blinking = false;
    return;
  }

  if (!blinking && now >= nextBlink) {

    blinking = true;
    blinkEnd = now + 140;
  }

  if (blinking && now >= blinkEnd) {

    blinking = false;
    nextBlink = now + random(2500, 5500);
  }
}

// ====================================================
// TOUCH INTERACTION
// ====================================================

void handleTouch() {

  unsigned long now = millis();

  bool currentTouch = digitalRead(TOUCH_PIN) == HIGH;

  if (currentTouch && !previousTouch) {
    touchStart = now;
  }

  if (!currentTouch && previousTouch) {

    unsigned long duration = now - touchStart;

    if (duration >= 1000) {

      sleeping = !sleeping;

      if (!sleeping) {

        if (autoMode) {
          setAutoMood(HAPPY);
        } else {
          manualMood = HAPPY;
        }
      }

      if (Blynk.connected()) {
        Blynk.virtualWrite(V10, sleeping ? 1 : 0);
      }

      Serial.println(sleeping ? "SLEEP" : "WAKE");

    } else if (sleeping) {

      sleeping = false;

      if (autoMode) {
        setAutoMood(HAPPY);
      } else {
        manualMood = HAPPY;
      }

      if (Blynk.connected()) {
        Blynk.virtualWrite(V10, 0);
      }

    } else if (autoMode) {

      setAutoMood(HAPPY);

    } else {

      manualMood = (Mood)((manualMood + 1) % 5);
    }

    updateLights();
    renderDisplay();
  }

  previousTouch = currentTouch;
}

// ====================================================
// BLYNK VIRTUAL PIN CALLBACKS
// ====================================================

// V0: Auto / Manual

BLYNK_WRITE(V0) {

  autoMode = param.asInt() == 1;

  if (autoMode) {
    setAutoMood(NEUTRAL);
  }

  updateLights();
}

// V1: RGB LED

BLYNK_WRITE(V1) {

  rgbManual = param.asInt() == 1;

  updateLights();
}

// V2: Heart LED

BLYNK_WRITE(V2) {

  heartManual = param.asInt() == 1;

  updateLights();
}

// V3: Face selection

BLYNK_WRITE(V3) {

  int value = constrain(param.asInt(), 0, 4);

  manualMood = (Mood)value;
  sleeping = false;

  if (Blynk.connected()) {
    Blynk.virtualWrite(V10, 0);
  }

  updateLights();
}

// V4: Brightness

BLYNK_WRITE(V4) {

  brightness = constrain(param.asInt(), 1, 255);

  applyBrightness();
}

// V5: Animation ON / OFF

BLYNK_WRITE(V5) {

  animationsEnabled = param.asInt() == 1;

  blinking = false;
  nextBlink = millis() + 2500;
}

// V6: Screen rotation

BLYNK_WRITE(V6) {

  applyRotation(param.asInt());
}

// V7: Screen inversion

BLYNK_WRITE(V7) {

  invertedScreen = param.asInt() == 1;

  display.invertDisplay(invertedScreen);
}

// V8: Custom message

BLYNK_WRITE(V8) {

  snprintf(
    customMessage,
    sizeof(customMessage),
    "%s",
    param.asStr()
  );
}

// V9: Display page

BLYNK_WRITE(V9) {

  page = constrain(param.asInt(), 0, 3);
}

// V10: Sleep / Wake

BLYNK_WRITE(V10) {

  sleeping = param.asInt() == 1;

  if (!sleeping && autoMode) {
    setAutoMood(HAPPY);
  }

  updateLights();
}

// V11: Eye style

BLYNK_WRITE(V11) {

  eyeStyle = constrain(param.asInt(), 0, 2);
}

// Sync settings after reconnection

BLYNK_CONNECTED() {

  Serial.println("BLYNK CONNECTED");

  Blynk.syncVirtual(
    V0, V1, V2, V3, V4, V5,
    V6, V7, V8, V9, V10, V11
  );
}

// ====================================================
// SETUP
// ====================================================

void setup() {

  Serial.begin(115200);

  pinMode(TOUCH_PIN, INPUT);

  pinMode(RGB_PIN, OUTPUT);
  pinMode(HEART_PIN, OUTPUT);

  digitalWrite(RGB_PIN, LOW);
  digitalWrite(HEART_PIN, LOW);

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {

    Serial.println("OLED ERROR");

    while (true) {
      delay(100);
    }
  }

  applyRotation(2);

  invertedScreen = false;
  display.invertDisplay(false);

  brightness = 200;
  applyBrightness();

  randomSeed(micros());

  nextBlink = millis() + 2500;
  nextMood = millis() + 12000;

  connectWiFi();

  Serial.println("DESK BUDDY STARTED");

  renderDisplay();
}

// ====================================================
// MAIN LOOP
// ====================================================

void loop() {

  serviceNetwork();

  handleTouch();

  updatePersonality();

  updateBlink();

  updateLights();

  if (millis() - lastRender >= 100) {

    lastRender = millis();

    renderDisplay();
  }
}
