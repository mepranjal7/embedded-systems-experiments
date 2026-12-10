# Board notes

## Arduino Uno / Nano (ATmega328P)

| Item | Value |
| :-- | :-- |
| Logic level | 5 V |
| Current per pin | 20 mA recommended, 40 mA absolute maximum |
| Total current, all pins | 200 mA |
| ADC | 10 bit, 0–1023, about 4.9 mV per step |
| PWM pins | 3, 5, 6, 9, 10, 11 |
| PWM frequency | about 490 Hz, pins 5 and 6 about 980 Hz |
| Hardware I2C | A4 SDA, A5 SCL |
| Hardware serial | D0 RX, D1 TX — do not use for anything else while flashing |
| Clock | 16 MHz |

## ESP32 DevKit V1 (ESP32-WROOM-32)

| Item | Value |
| :-- | :-- |
| Logic level | 3.3 V — **not 5 V tolerant** |
| Current per pin | 40 mA absolute maximum, use a transistor above 12 mA |
| ADC | 12 bit, 0–4095, non-linear near the rails |
| ADC pins | GPIO32–39, ADC1 only (ADC2 is used by Wi-Fi) |
| PWM | 16 channels, any output pin, 1 Hz to 40 MHz |
| Hardware I2C | default GPIO21 SDA, GPIO22 SCL, any pin works |
| Strapping pins | GPIO0, 2, 12, 15 — avoid for inputs at boot |
| Input-only pins | GPIO34, 35, 36, 39 — no pull-ups, no output |
| On-board LED | GPIO2 on most boards |

## Level shifting

| Situation | Solution |
| :-- | :-- |
| 5 V sensor output → ESP32 input | Resistor divider (1 kΩ / 2 kΩ) or a level shifter |
| ESP32 output → 5 V sensor input | Usually works; 3.3 V is above the 0.6 × VCC threshold for most 5 V logic |
| 5 V module with I2C pull-ups | Power the module at 3.3 V, or remove its pull-ups and add 3.3 V ones |
| Long I2C run | Lower the pull-up value to 2.2 kΩ, or use a bus extender |

## Measurement habits that save time

1. Check the supply with a multimeter before you connect a board.
2. Check continuity of every jumper you made by hand.
3. Check the ground connection between boards first when nothing works.
4. Put a 100 nF capacitor across the supply pins of any IC on a breadboard.
5. Photograph the wiring before you change it.
