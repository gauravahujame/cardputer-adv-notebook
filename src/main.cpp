#include <Arduino.h>
#include <M5Cardputer.h>
#include <SD.h>
#include <SPI.h>
#include <WiFi.h>
#include <esp_system.h>
#include "keyboard_navigation.h"

namespace {
constexpr int kSdSck = 40;
constexpr int kSdMiso = 39;
constexpr int kSdMosi = 14;
constexpr int kSdCs = 12;
constexpr uint32_t kRefreshMs = 500;

uint8_t page = 0;
bool sdPresent = false;
bool scanning = false;
int16_t networkCount = -1;
char lastKey = '-';
uint32_t lastDraw = 0;
bool dirty = true;
uint32_t lastKeyboardSignature = 0;

void draw() {
  auto &lcd = M5Cardputer.Display;
  lcd.fillScreen(TFT_BLACK);
  lcd.setTextColor(TFT_GREEN, TFT_BLACK);
  lcd.setTextSize(1);
  lcd.setCursor(4, 3);
  lcd.printf("Cardputer ADV  %u/5", page + 1);
  lcd.drawFastHLine(0, 17, lcd.width(), TFT_DARKGREY);
  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.setCursor(4, 23);
  switch (page) {
    case 0:
      lcd.printf("Board: %s\n", M5.getBoard() == m5::board_t::board_M5CardputerADV ? "ADV detected" : "UNKNOWN / WRONG");
      lcd.printf("Chip: %s\n", ESP.getChipModel());
      lcd.printf("Flash: %u MB\n", ESP.getFlashChipSize() / (1024 * 1024));
      lcd.printf("Heap: %u free\n", ESP.getFreeHeap());
      lcd.printf("Uptime: %lu s", millis() / 1000);
      break;
    case 1:
      lcd.printf("Last key: %c\n", lastKey);
      lcd.print("Press any key to verify.\n");
      lcd.print("Enter: next page\n");
      lcd.print("A: brief audio tone\n");
      lcd.print("W: Wi-Fi scan");
      break;
    case 2: {
      const int mv = M5Cardputer.Power.getBatteryVoltage();
      const int level = M5Cardputer.Power.getBatteryLevel();
      lcd.printf("Battery: %s", mv > 0 ? "available" : "unavailable");
      if (mv > 0) lcd.printf(" %d mV", mv);
      lcd.println();
      if (level >= 0 && level <= 100) lcd.printf("Level: %d%%\n", level);
      lcd.printf("microSD: %s\n", sdPresent ? "mounted" : "absent/error");
      if (sdPresent) lcd.printf("Capacity: %llu MB", (unsigned long long)(SD.cardSize() / (1024 * 1024)));
      break;
    }
    case 3:
      lcd.printf("Wi-Fi: %s\n", scanning ? "scanning" : "idle");
      if (!scanning && networkCount >= 0) lcd.printf("Networks: %d\n", networkCount);
      if (!scanning && networkCount == -2) lcd.print("Scan failed\n");
      lcd.print("Press W to scan.\n");
      lcd.print("No connection or credentials.");
      break;
    case 4: {
      float x = 0, y = 0, z = 0;
      const bool ok = M5.Imu.getAccel(&x, &y, &z);
      lcd.printf("BMI270: %s\n", ok ? "reading" : "unavailable");
      if (ok) lcd.printf("Accel: %.2f %.2f %.2f g\n", x, y, z);
      lcd.print("Audio: press A for tone");
      break;
    }
  }
  lcd.drawFastHLine(0, 119, lcd.width(), TFT_DARKGREY);
  lcd.setCursor(4, 124);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  lcd.print("Enter/arrows page  A tone  W scan");
}

void handleKeys() {
  const auto &keys = M5Cardputer.Keyboard.keysState();
  uint32_t signature = keyboard_navigation::signature(keys);
  if (signature == lastKeyboardSignature) return;
  lastKeyboardSignature = signature;
  if (!M5Cardputer.Keyboard.isPressed()) return;
  if (keys.enter) page = (page + 1) % 5;
  int step = keyboard_navigation::step(keys.up, keys.down, keys.left, keys.right, keys.word);
  page = keyboard_navigation::select(page, 5, step);
  for (char key : keys.word) {
    lastKey = key;
    if (key == 'a' || key == 'A') M5Cardputer.Speaker.tone(1000, 150);
    if ((key == 'w' || key == 'W') && !scanning) {
      WiFi.mode(WIFI_STA);
      int result = WiFi.scanNetworks(true, false, false, 500);
      scanning = result == WIFI_SCAN_RUNNING;
      networkCount = scanning ? -1 : -2;
    }
  }
  dirty = true;
}
}  // namespace

void setup() {
  Serial.begin(115200);
  auto config = M5.config();
  config.internal_imu = true;
  M5Cardputer.begin(config, true);
  M5Cardputer.Display.setRotation(0);
  SPI.begin(kSdSck, kSdMiso, kSdMosi, kSdCs);
  sdPresent = SD.begin(kSdCs, SPI, 10000000) && SD.cardType() != CARD_NONE;
  Serial.printf("ADV diagnostics; board=%d sd=%d\n", (int)M5.getBoard(), sdPresent);
  draw();
}

void loop() {
  M5Cardputer.update();
  handleKeys();
  if (scanning) {
    const int result = WiFi.scanComplete();
    if (result >= 0 || result == WIFI_SCAN_FAILED) {
      scanning = false;
      networkCount = result;
      WiFi.scanDelete();
      dirty = true;
    }
  }
  if (dirty || ((page == 0 || page == 4) && millis() - lastDraw >= kRefreshMs)) {
    draw();
    lastDraw = millis();
    dirty = false;
  }
  delay(5);
}
