// Experiment 08 - Serial command shell
// Board: Arduino Uno/Nano or ESP32 DevKit V1
//
// A line-buffered parser with three commands. The pattern is reused in the
// servo controller and the parking assistant.

#define BOARD_ESP32 0

#if BOARD_ESP32
const uint8_t PIN_LED = 2;
#else
const uint8_t PIN_LED = 13;
#endif

const uint8_t ANALOG_PIN = A0;

char buffer[32];
uint8_t length = 0;

void help() {
  Serial.println(F("commands:"));
  Serial.println(F("  led on | led off"));
  Serial.println(F("  read        read the analog pin"));
  Serial.println(F("  help"));
}

void handle(char *line) {
  while (*line == ' ') line++;
  if (*line == '\0') return;

  if (strcasecmp(line, "led on") == 0) {
    digitalWrite(PIN_LED, HIGH);
    Serial.println(F("LED on"));
  } else if (strcasecmp(line, "led off") == 0) {
    digitalWrite(PIN_LED, LOW);
    Serial.println(F("LED off"));
  } else if (strcasecmp(line, "read") == 0) {
    int value = analogRead(ANALOG_PIN);
    Serial.print(F("A0 = "));
    Serial.print(value);
#if BOARD_ESP32
    Serial.print(F("  ("));
    Serial.print((value / 4095.0f) * 3.3f, 3);
    Serial.println(F(" V)"));
#else
    Serial.print(F("  ("));
    Serial.print((value / 1023.0f) * 5.0f, 3);
    Serial.println(F(" V)"));
#endif
  } else if (strcasecmp(line, "help") == 0) {
    help();
  } else {
    Serial.print(F("unknown command: "));
    Serial.println(line);
    help();
  }
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("experiment 08: serial shell"));
  help();
}

void loop() {
  while (Serial.available()) {
    char c = (char)Serial.read();

    if (c == '\r') continue;

    if (c == '\n') {
      buffer[length] = '\0';
      handle(buffer);
      length = 0;
      continue;
    }

    if (c == 8 || c == 127) {          // backspace
      if (length > 0) length--;
      continue;
    }

    if (length < sizeof(buffer) - 1) {
      buffer[length++] = c;
    } else {
      Serial.println(F("line too long, cleared"));
      length = 0;
    }
  }
}
