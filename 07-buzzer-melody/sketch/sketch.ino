// Experiment 07 - Buzzer melody
// Board: Arduino Uno/Nano or ESP32 DevKit V1
//
// Plays a melody from a table, then shows a non-blocking version so the loop
// stays free.

#define BOARD_ESP32 0

#if BOARD_ESP32
const uint8_t PIN_BUZZER = 19;
#else
const uint8_t PIN_BUZZER = 8;
#endif

struct Note {
  uint16_t frequency;   // 0 means rest
  uint16_t duration;    // milliseconds
};

// A short rising and falling phrase. Not a copyrighted melody.
const Note MELODY[] = {
  {523, 200}, {587, 200}, {659, 200}, {698, 200},
  {784, 300}, {0, 150},
  {784, 200}, {698, 200}, {659, 200}, {587, 200},
  {523, 400}, {0, 300},
};
const uint8_t NOTE_COUNT = sizeof(MELODY) / sizeof(MELODY[0]);

void playBlocking() {
  Serial.println(F("blocking version"));
  for (uint8_t i = 0; i < NOTE_COUNT; i++) {
    if (MELODY[i].frequency == 0) {
      noTone(PIN_BUZZER);
    } else {
      tone(PIN_BUZZER, MELODY[i].frequency);
    }
    delay(MELODY[i].duration);
    noTone(PIN_BUZZER);
    delay(20);                 // small gap so repeated notes are distinct
  }
}

void setup() {
  pinMode(PIN_BUZZER, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("experiment 07: buzzer melody"));
  playBlocking();
  Serial.println(F("now non-blocking - the loop keeps printing every 500 ms"));
}

void loop() {
  static uint8_t index = 0;
  static unsigned long noteStart = 0;
  static bool started = false;

  unsigned long now = millis();

  if (!started) {
    started = true;
    noteStart = now;
    if (MELODY[0].frequency) tone(PIN_BUZZER, MELODY[0].frequency);
  }

  if (now - noteStart >= MELODY[index].duration) {
    noTone(PIN_BUZZER);
    index = (index + 1) % NOTE_COUNT;
    noteStart = now;
    if (MELODY[index].frequency) tone(PIN_BUZZER, MELODY[index].frequency);
  }

  static unsigned long lastPrint = 0;
  if (now - lastPrint >= 500) {
    lastPrint = now;
    Serial.print(F("loop alive, note "));
    Serial.println(index);
  }
}
