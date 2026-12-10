// Experiment 04 - Servo sweep
// Board: Arduino Uno/Nano or ESP32 DevKit V1
//
// The Arduino version uses the Servo library. The ESP32 version writes the
// PWM duty directly, which shows what the library hides.

#define BOARD_ESP32 0

#if BOARD_ESP32
const uint8_t PIN_SERVO = 13;
const uint8_t PWM_CHANNEL = 0;
const uint16_t SERVO_MIN_US = 600;
const uint16_t SERVO_MAX_US = 2300;

void servoBegin() {
  ledcSetup(PWM_CHANNEL, 50, 16);
  ledcAttachPin(PIN_SERVO, PWM_CHANNEL);
}

void servoWriteUs(uint16_t us) {
  // duty = pulse_us * 65535 / 20000
  uint32_t duty = (uint32_t)us * 65535UL / 20000UL;
  ledcWrite(PWM_CHANNEL, duty);
}
#else
#include <Servo.h>
const uint8_t PIN_SERVO = 9;
const uint8_t SERVO_MIN_DEG = 10;    // stay away from the mechanical stops
const uint8_t SERVO_MAX_DEG = 170;
Servo servo;

void servoBegin() { servo.attach(PIN_SERVO); }
void servoWriteDeg(uint8_t deg) { servo.write(deg); }
#endif

void setup() {
  servoBegin();
  Serial.begin(115200);
  Serial.println(F("experiment 04: servo sweep"));
  Serial.println(F("expect a smooth sweep with no buzzing at either end"));
}

void loop() {
  for (int step = 0; step <= 100; step++) {
#if BOARD_ESP32
    uint16_t us = SERVO_MIN_US + (uint16_t)((SERVO_MAX_US - SERVO_MIN_US) * (step / 100.0f));
    servoWriteUs(us);
    if (step % 10 == 0) { Serial.print(us); Serial.println(F(" us")); }
#else
    uint8_t deg = SERVO_MIN_DEG + (uint8_t)((SERVO_MAX_DEG - SERVO_MIN_DEG) * (step / 100.0f));
    servoWriteDeg(deg);
    if (step % 10 == 0) { Serial.print(deg); Serial.println(F(" deg")); }
#endif
    delay(25);
  }

  for (int step = 100; step >= 0; step--) {
#if BOARD_ESP32
    uint16_t us = SERVO_MIN_US + (uint16_t)((SERVO_MAX_US - SERVO_MIN_US) * (step / 100.0f));
    servoWriteUs(us);
#else
    uint8_t deg = SERVO_MIN_DEG + (uint8_t)((SERVO_MAX_DEG - SERVO_MIN_DEG) * (step / 100.0f));
    servoWriteDeg(deg);
#endif
    delay(25);
  }
}
