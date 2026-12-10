// Experiment 09 - ESP32 Wi-Fi scan
// Board: ESP32 DevKit V1 only
//
// Prints every visible access point with channel, signal and encryption.
// Use this to pick a quiet channel for your own access point.

#include <WiFi.h>

unsigned long lastScan = 0;
const unsigned long SCAN_PERIOD_MS = 15000;

const char *AUTH_NAMES[] = {
  "open", "WEP", "WPA", "WPA2", "WPA/WPA2", "WPA2-ENT", "WPA3", "WPA2/WPA3", "unknown"
};

const char *authName(wifi_auth_mode_t mode) {
  switch (mode) {
    case WIFI_AUTH_OPEN:            return "open";
    case WIFI_AUTH_WEP:             return "WEP";
    case WIFI_AUTH_WPA_PSK:         return "WPA";
    case WIFI_AUTH_WPA2_PSK:        return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:    return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2-ENT";
    case WIFI_AUTH_WPA3_PSK:        return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK:   return "WPA2/WPA3";
    default:                        return "unknown";
  }
}

const char *bandOf(int32_t channel) {
  return channel <= 14 ? "2.4 GHz" : "5 GHz";
}

void runScan() {
  Serial.println(F("\nscanning..."));
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  int found = WiFi.scanNetworks(false, true);   // blocking, include hidden
  if (found <= 0) {
    Serial.println(F("no networks found"));
    return;
  }

  Serial.printf("%-2s %-32s %-4s %-8s %-10s %s\n", "#", "SSID", "CH", "RSSI", "BAND", "SECURITY");
  Serial.println(F("---------------------------------------------------------------------------"));

  // Sort by signal strength using a simple selection sort over indices.
  int order[32];
  int n = found < 32 ? found : 32;
  for (int i = 0; i < n; i++) order[i] = i;

  for (int i = 0; i < n - 1; i++) {
    int best = i;
    for (int j = i + 1; j < n; j++) {
      if (WiFi.RSSI(order[j]) > WiFi.RSSI(order[best])) best = j;
    }
    if (best != i) {
      int t = order[i];
      order[i] = order[best];
      order[best] = t;
    }
  }

  for (int i = 0; i < n; i++) {
    int idx = order[i];
    String ssid = WiFi.SSID(idx);
    if (ssid.length() == 0) ssid = "<hidden>";
    if (ssid.length() > 30) ssid = ssid.substring(0, 30);

    Serial.printf("%-2d %-32s %-4d %-8d %-10s %s\n",
                  i + 1,
                  ssid.c_str(),
                  WiFi.channel(idx),
                  WiFi.RSSI(idx),
                  bandOf(WiFi.channel(idx)),
                  authName(WiFi.encryptionType(idx)));
  }

  Serial.printf("\n%d networks. Strongest signal: %d dBm\n", found, WiFi.RSSI(order[0]));
  Serial.println(F("RSSI guide: -50 excellent, -67 good, -75 weak, -85 unusable"));
  WiFi.scanDelete();
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println(F("experiment 09: Wi-Fi scan"));
  runScan();
  lastScan = millis();
}

void loop() {
  if (millis() - lastScan >= SCAN_PERIOD_MS) {
    lastScan = millis();
    runScan();
  }
}
