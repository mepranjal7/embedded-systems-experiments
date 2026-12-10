// Experiment 05 - Ultrasonic distance
// Board: Arduino Uno/Nano (5 V) or ESP32 DevKit V1 (3.3 V, divider on ECHO)
//
// Median of three pings, printed four times a second.

#define BOARD_ESP32 0

#if BOARD_ESP32
const uint8_t PIN_TRIG = 5;
const uint8_t PIN_ECHO = 18;   // through a 1k/2k divider
#else
const uint8_t PIN_TRIG = 9;
const uint8_t PIN_ECHO = 10;
#endif

const unsigned long ECHO_TIMEOUT_US = 30000;
const unsigned long PRINT_MS = 250;

unsigned long lastPrintMs = 0;

float pingOnceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(4);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long us = pulseIn(PIN_ECHO, HIGH, ECHO_TIMEOUT_US);
  if (us == 0) return -1.0f;
  return (us / 2.0f) * 0.0343f;
}

float readMedianCm() {
  float v[3];
  uint8_t good = 0;
  for (uint8_t i = 0; i < 3; i++) {
    float d = pingOnceCm();
    if (d > 0) v[good++] = d;
    delay(20);
  }
  if (good == 0) return -1.0f;
  if (good == 1) return v[0];
  if (good == 2) return (v[0] + v[1]) / 2.0f;
  // three values: sort and take the middle
  float a = v[0], b = v[1], c = v[2];
  if (a > b) { float t = a; a = b; b = t; }
  if (b > c) { float t = b; b = c; c = t; }
  if (a > b) { float t = a; a = b; b = t; }
  return b;
}

void setup() {
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  digitalWrite(PIN_TRIG, LOW);
  Serial.begin(115200);
  Serial.println(F("experiment 05: ultrasonic distance"));
  Serial.println(F("hold a flat board at 10, 30, 60, 100 cm and compare with a tape"));
}

void loop() {
  if (millis() - lastPrintMs < PRINT_MS) return;
  lastPrintMs = millis();

  float cm = readMedianCm();
  if (cm < 0) {
    Serial.println(F("no echo - check wiring, divider and that the object is in the beam"));
  } else {
    Serial.print(cm, 1);
    Serial.println(F(" cm"));
  }
}
