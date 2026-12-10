// Experiment 01 - Blink and heartbeat
// Board: Arduino Uno/Nano or ESP32 DevKit V1
//
// Two independent timings without delay(). Change the BOARD_ESP32 define for
// an ESP32 build.

#define BOARD_ESP32 0

#if BOARD_ESP32
const uint8_t LED_SLOW = 2;      // on-board LED on most ESP32 boards
#else
const uint8_t LED_SLOW = 13;     // on-board LED on an Uno/Nano
#endif
const uint8_t LED_FAST = 5;      // external LED with a 220 ohm resistor

const unsigned long SLOW_PERIOD_MS = 1000;   // 1 Hz square wave
const unsigned long FAST_PERIOD_MS = 2000;   // heartbeat period
const unsigned long FAST_ON_MS     = 60;     // short pulse

unsigned long slowStart = 0;
unsigned long fastStart = 0;
bool slowState = false;
bool fastState = false;

void setup() {
  pinMode(LED_SLOW, OUTPUT);
  pinMode(LED_FAST, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("experiment 01: blink and heartbeat"));
  Serial.println(F("expect: slow LED 1 Hz, fast LED 60 ms every 2 s"));
  slowStart = millis();
  fastStart = millis();
}

void loop() {
  unsigned long now = millis();

  if (now - slowStart >= SLOW_PERIOD_MS / 2) {
    slowStart = now;
    slowState = !slowState;
    digitalWrite(LED_SLOW, slowState);
  }

  unsigned long fastPhase = (now - fastStart) % FAST_PERIOD_MS;
  bool fastShouldBeOn = fastPhase < FAST_ON_MS;

  if (fastShouldBeOn != fastState) {
    fastState = fastShouldBeOn;
    digitalWrite(LED_FAST, fastState);
  }

  // The loop never blocks, so both timings stay accurate even if more work is
  // added later.
}
