// Experiment 02 - Button with debounce
// Board: Arduino Uno/Nano or ESP32 DevKit V1
//
// Counts every edge twice: raw and debounced. Press ten times and compare.

#define BOARD_ESP32 0

#if BOARD_ESP32
const uint8_t PIN_BUTTON = 4;
const uint8_t PIN_LED    = 2;
#else
const uint8_t PIN_BUTTON = 2;
const uint8_t PIN_LED    = 13;
#endif

const unsigned long DEBOUNCE_MS = 25;

int rawCount = 0;
int debouncedCount = 0;

bool rawLast = HIGH;
bool stableState = HIGH;
bool lastRawForStable = HIGH;
unsigned long lastEdgeMs = 0;

void setup() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("experiment 02: debounce"));
  Serial.println(F("press the button ten times, then compare the counters"));
}

void loop() {
  bool raw = digitalRead(PIN_BUTTON);
  unsigned long now = millis();

  // Raw edge count: every transition is counted, including bounce.
  if (raw != rawLast) {
    rawLast = raw;
    rawCount++;
    // Print only on release so the log stays readable.
    if (raw == HIGH) {
      Serial.print(F("raw count: "));
      Serial.println(rawCount);
    }
  }

  // Debounce: accept a change only after the input has been stable for
  // DEBOUNCE_MS.
  if (raw != lastRawForStable) {
    lastRawForStable = raw;
    lastEdgeMs = now;
  }

  if (now - lastEdgeMs >= DEBOUNCE_MS && raw != stableState) {
    stableState = raw;
    if (stableState == LOW) {
      debouncedCount++;
      digitalWrite(PIN_LED, HIGH);
      Serial.print(F("debounced press #"));
      Serial.print(debouncedCount);
      Serial.print(F("   raw edges so far: "));
      Serial.println(rawCount);
    } else {
      digitalWrite(PIN_LED, LOW);
    }
  }
}
