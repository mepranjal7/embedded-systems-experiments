# Embedded Systems Experiments

Ten small, independent experiments. Each folder holds one sketch, one wiring note and one paragraph that
states what the experiment proves and where it fails.

Every experiment runs alone. Copy one folder into the Arduino IDE and it works. Nothing depends on a shared
library or on another experiment.

| | |
| :-- | :-- |
| **Boards** | Arduino Uno/Nano (5 V) and ESP32 DevKit V1 (3.3 V) |
| **Language** | Embedded C / C++ (Arduino framework) |
| **Status** | **Code written. None of the experiments has been run on hardware yet.** |

---

## Why this repository exists

Reading about GPIO, PWM and interrupts is not the same as making them work. These experiments are the
smallest builds that show one concept each. They are also the bench tests I use before starting a larger
project, because if the PWM or the I2C bus does not work here, it will not work in the tank monitor either.

## Index

| # | Experiment | Board | Concept |
| :-- | :-- | :-- | :-- |
| 01 | Blink and heartbeat | Arduino / ESP32 | GPIO output, non-blocking timing with `millis()` |
| 02 | Button with debounce | Arduino / ESP32 | Digital input, pull-up, contact bounce |
| 03 | PWM LED fade | Arduino / ESP32 | PWM duty cycle, perceived brightness |
| 04 | Servo sweep | Arduino / ESP32 | 50 Hz PWM, pulse width to angle |
| 05 | Ultrasonic distance | Arduino / ESP32 | Time of flight, echo timing |
| 06 | I2C LCD hello | Arduino / ESP32 | I2C bus, device address, display driver |
| 07 | Buzzer melody | Arduino / ESP32 | Tone generation, arrays, non-blocking sequence |
| 08 | Serial command shell | Arduino / ESP32 | UART receive, line buffering, parsing |
| 09 | ESP32 Wi-Fi scan | ESP32 only | Wi-Fi radio, station mode, scan results |
| 10 | ESP32 web toggle | ESP32 only | Minimal HTTP server, GPIO over the network |

## Shared conventions

| Item | Arduino | ESP32 |
| :-- | :-- | :-- |
| On-board LED | D13, active high | GPIO2, active high |
| Button | D2 to GND, `INPUT_PULLUP` | GPIO4 to GND, `INPUT_PULLUP` |
| Serial baud | 115200 | 115200 |

Use a 220 Ω resistor in series with any external LED. The on-board LED already has one.

## Experiment 01 — Blink and heartbeat

Two LEDs: one blinks every 500 ms, the other gives a short heartbeat flash every 2 s. The point is that
`delay()` blocks. With two `delay()` calls in one loop the timings interfere, so the sketch uses `millis()`.

```
expected: LED1 1 Hz square wave, LED2 a 60 ms pulse every 2000 ms
```

## Experiment 02 — Button with debounce

A mechanical button does not make one clean transition. It makes a burst of them over 5–20 ms. The sketch
counts every edge twice: once without debounce, once with a 25 ms lockout. Press the button ten times and
compare the two counters.

```
expected: raw count 60-120, debounced count exactly 10
```

This is why a menu button that "jumps two items" is a software bug, not a broken switch.

## Experiment 03 — PWM LED fade

Sweeps the PWM duty from 0 to maximum and back. On the Arduino this uses `analogWrite` (8-bit, 490 Hz on
most pins). On the ESP32 the same call uses the LEDC peripheral with 8-bit resolution.

The eye is not linear: a 50 % duty does not look half as bright. That is why the sketch also shows a
gamma-corrected fade, which looks even to the eye.

## Experiment 04 — Servo sweep

Moves a servo slowly from one limit to the other. On the Arduino this uses the `Servo` library. On the
ESP32 the sketch writes the PWM duty directly, which shows what the library hides.

```
expected: smooth sweep, no buzzing at either end
buzz at an end: the pulse width is outside the servo's mechanical range
```

## Experiment 05 — Ultrasonic distance

One HC-SR04 ping, converted to centimetres, printed every 250 ms. Three pings are taken and the median is
used, so one bad echo does not show up as a jump.

```
distance_cm = echo_us * 0.0343 / 2
```

Wiring note: on a 5 V Arduino the ECHO pin connects directly. On the ESP32 use a 1 kΩ / 2 kΩ divider.

## Experiment 06 — I2C LCD hello

Writes a counter and the uptime to a 16x2 LCD. First run an I2C scan and note the address: `0x27` or `0x3F`.

This experiment is the reason the tank monitor works at all: if the LCD does not appear on the bus, no
amount of application code will help.

## Experiment 07 — Buzzer melody

Plays a short melody from a table of `{frequency, duration}` pairs. The Arduino version is blocking, which
is correct here because nothing else must run. A note at the end shows the non-blocking version.

## Experiment 08 — Serial command shell

A line-buffered command parser. Type `led on`, `led off`, `read`, `help`. The parser is the same pattern used
in the servo controller and the parking assistant.

```
> led on
LED on
> read
A0 = 512
```

## Experiment 09 — ESP32 Wi-Fi scan (ESP32 only)

Scans for access points and prints the SSID, channel, RSSI and encryption type in a table. Useful before you
choose a channel for your own access point: pick the least crowded one.

## Experiment 10 — ESP32 web toggle (ESP32 only)

A minimal HTTP server with one button that switches the on-board LED. The page is a string in flash. This is
the smallest possible version of the IoT dashboard.

```
open http://<esp32-ip>/          page with one button
     http://<esp32-ip>/toggle    flips the LED, returns JSON
```

## Repository layout

```
embedded-systems-experiments/
├── assets/cover.svg
├── 01-blink-heartbeat/
│   ├── README.md
│   └── sketch/sketch.ino
├── 02-button-debounce/
├── 03-pwm-fade/
├── 04-servo-sweep/
├── 05-ultrasonic-distance/
├── 06-i2c-lcd/
├── 07-buzzer-melody/
├── 08-serial-shell/
├── 09-esp32-wifi-scan/
├── 10-esp32-web-toggle/
├── docs/board-notes.md
├── CHANGELOG.md
├── ROADMAP.md
├── LICENSE
└── README.md
```

## Results

No experiment has been run on hardware yet. Each folder's README lists the observation to expect and the
usual fault for that circuit. When a test is run, the measured result is added to that file — not to this
table, so that the record stays next to the code.

## License

MIT — see [LICENSE](LICENSE).
