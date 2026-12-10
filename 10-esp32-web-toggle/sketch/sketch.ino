// Experiment 10 - ESP32 web toggle
// Board: ESP32 DevKit V1 only
//
// The smallest HTTP server: one page, one button, one GPIO.

#include <WiFi.h>
#include <WebServer.h>

const char *WIFI_SSID = "your-network";
const char *WIFI_PASSWORD = "your-password";

const uint8_t PIN_LED = 2;
WebServer server(80);

bool ledState = false;

const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>toggle</title>
<style>
 body{background:#0b0f14;color:#e6edf3;font-family:ui-monospace,monospace;
      display:grid;place-items:center;height:100vh;margin:0}
 button{font:inherit;padding:14px 22px;border-radius:10px;cursor:pointer;
        background:#111821;color:#22d3ee;border:1px solid #1e2c3a}
 button:hover{border-color:#22d3ee}
</style></head>
<body>
 <div>
  <p>LED is <b id="s">unknown</b></p>
  <button onclick="toggle()">Toggle</button>
 </div>
<script>
 async function toggle(){
   const r = await fetch('/toggle', {cache:'no-store'});
   document.getElementById('s').textContent = (await r.json()).led ? 'ON' : 'OFF';
 }
</script>
</body></html>)HTML";

void handleRoot() {
  server.send_P(200, "text/html", PAGE);
}

void handleToggle() {
  ledState = !ledState;
  digitalWrite(PIN_LED, ledState);
  Serial.printf("LED %s\n", ledState ? "on" : "off");
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", ledState ? "{\"led\":true}" : "{\"led\":false}");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("connecting");
  for (uint8_t i = 0; i < 40 && WiFi.status() != WL_CONNECTED; i++) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("no connection - check SSID, password and that the network is 2.4 GHz");
    return;
  }

  Serial.print("open http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.begin();
}

void loop() {
  server.handleClient();
}
