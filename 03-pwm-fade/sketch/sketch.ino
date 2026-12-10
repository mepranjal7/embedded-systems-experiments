// Experiment 03 - PWM LED fade
// Board: Arduino Uno/Nano or ESP32 DevKit V1
//
// Compares a linear duty sweep with a gamma-corrected sweep. The corrected
// one looks even to the eye.

#define BOARD_ESP32 0

#if BOARD_ESP32
const uint8_t PIN_LED = 5;
const uint8_t PWM_CHANNEL = 0;
const uint16_t PWM_FREQ = 5000;
const uint8_t PWM_BITS = 8;
#else
const uint8_t PIN_LED = 9;    // PWM capable on an Uno
#endif

const uint16_t STEP_MS = 12;

void setDuty(uint8_t duty) {
#if BOARD_ESP32
  ledcWrite(PWM_CHANNEL, duty);
#else
  analogWrite(PIN_LED, duty);
#endif
}

// Approximate perceptually linear curve. duty^2.2 scaled to 0..255.
uint8_t gammaCorrect(uint8_t duty) {
  float x = duty / 255.0f;
  float y = powf(x, 2.2f);
  return (uint8_t)(y * 255.0f + 0.5f);
}

void setup() {
#if BOARD_ESP32
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_BITS);
  ledcAttachPin(PIN_LED, PWM_CHANNEL);
#else
  pinMode(PIN_LED, OUTPUT);
#endif
  Serial.begin(115200);
  Serial.println(F("experiment 03: PWM fade"));
  Serial.println(F("first pass linear, second pass gamma corrected - watch the difference"));
}

void loop() {
  Serial.println(F("linear fade"));
  for (int d = 0; d <= 255; d++) {
    setDuty((uint8_t)d);
    delay(STEP_MS);
  }
  for (int d = 255; d >= 0; d--) {
    setDuty((uint8_t)d);
    delay(STEP_MS);
  }

  Serial.println(F("gamma corrected fade"));
  for (int d = 0; d <= 255; d++) {
    setDuty(gammaCorrect((uint8_t)d));
    delay(STEP_MS);
  }
  for (int d = 255; d >= 0; d--) {
    setDuty(gammaCorrect((uint8_t)d));
    delay(STEP_MS);
  }
}
