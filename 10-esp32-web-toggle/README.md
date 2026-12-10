# Experiment 10 — ESP32 web toggle

The smallest useful web server: one page, one button, one GPIO.

## Wiring

Nothing to wire. The sketch uses the on-board LED on GPIO2.

## Run

1. Put your Wi-Fi name and password in the two defines at the top of the sketch.
2. Upload and open the serial monitor at 115200.
3. The sketch prints an IP address. Open it in a browser on the same network.
4. Press the button. The on-board LED changes state and the page updates.

## Endpoints

| Path | Method | Result |
| :-- | :-- | :-- |
| `/` | GET | HTML page with one button |
| `/toggle` | GET | Flips the LED, returns `{"led":true}` |

## What it proves

- The ESP32 can join an existing network and answer HTTP requests.
- A whole page can live in flash as a single string.
- A browser is a complete user interface, so no app is needed.

## Where it fails

| Symptom | Cause |
| :-- | :-- |
| Page loads, button does nothing | The `/toggle` handler is registered after `server.begin()` |
| IP address never appears | Wrong SSID or password, or a 5 GHz-only network |
| LED changes on the board, page does not update | The page was cached; add `Cache-Control: no-store` |
| Works on a laptop, not on a phone | The phone is on mobile data, not on the same Wi-Fi |

## Next step

This experiment is the base of [`esp32-iot-dashboard`](https://github.com/mepranjal7/esp32-iot-dashboard),
which adds a static file system, a JSON API and a chart.
