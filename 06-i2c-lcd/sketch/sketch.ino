// Experiment 06 - I2C LCD hello
// Board: Arduino Uno/Nano or ESP32 DevKit V1
//
// Writes a counter and the uptime. Run an I2C scan first: the address is
// 0x27 on most backpacks and 0x3F on some.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define BOARD_ESP32 0

const uint8_t LCD_ADDRESS = 0x27;
LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

unsigned long counter = 0;
unsigned long lastUpdate = 0;

void scanBus() {
  Serial.println(F("I2C scan:"));
  uint8_t found = 0;
  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print(F("  device at 0x"));
      if (address < 16) Serial.print('0');
      Serial.println(address, HEX);
      found++;
    }
  }
  if (found == 0) {
    Serial.println(F("  nothing found - check SDA, SCL, power and common ground"));
  }
}

void setup() {
#if BOARD_ESP32
  Wire.begin(21, 22);
#else
  Wire.begin();
#endif
  Serial.begin(115200);
  Serial.println(F("experiment 06: I2C LCD"));

  scanBus();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(F("I2C OK at 0x"));
  lcd.print(LCD_ADDRESS, HEX);
  delay(1200);
  lcd.clear();
}

void loop() {
  if (millis() - lastUpdate < 500) return;
  lastUpdate = millis();
  counter++;

  char line[17];
  snprintf(line, sizeof(line), "count %lu", counter);
  lcd.setCursor(0, 0);
  lcd.print(F("                "));
  lcd.setCursor(0, 0);
  lcd.print(line);

  snprintf(line, sizeof(line), "up %lu s", millis() / 1000UL);
  lcd.setCursor(0, 1);
  lcd.print(F("                "));
  lcd.setCursor(0, 1);
  lcd.print(line);

  if (counter % 10 == 0) {
    Serial.print(F("count "));
    Serial.println(counter);
  }
}
