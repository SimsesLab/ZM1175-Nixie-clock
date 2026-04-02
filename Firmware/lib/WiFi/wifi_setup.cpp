#include "wifi_setup.h"

boolean connectToWiFi(void) {
  Serial.println("\n--- Attempting WiFi Connection ---");
  Serial.printf("Target SSID: '%s'\n", ssid);

  // Disconnect any previous connection
  WiFi.disconnect(true);
  delay(1000);

  // Force radio ON
  WiFi.forceSleepWake();
  delay(1000);

  // Set mode and hostname
  WiFi.mode(WIFI_STA);
  WiFi.hostname(hostname);

  // Force 802.11b mode
  Serial.println("Setting PHY mode to 802.11b...");
  WiFi.setPhyMode(WIFI_PHY_MODE_11B);
  delay(1000);

  Serial.println("Calling WiFi.begin()...");
  WiFi.begin(ssid, password);
  delay(1000);

  int maxAttempts = 60;
  int attempt = 0;
  int lastStatus = -1;

  while (WiFi.status() != WL_CONNECTED && attempt < maxAttempts) {
    delay(500);
    int currentStatus = WiFi.status();
    if (currentStatus != lastStatus) {
      Serial.printf("  Attempt %d/%d - Status: %d\n", attempt + 1, maxAttempts, currentStatus);
      lastStatus = currentStatus;
    }
    attempt++;
  }

  Serial.println("");

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi connected.");
    Serial.printf("  IP: %s\n", WiFi.localIP().toString().c_str());
    Serial.printf("  Signal: %d dBm\n", WiFi.RSSI());
    return true;
  } else {
    Serial.println("WiFi connection failed.");
    Serial.printf("  Final status: %d\n", WiFi.status());
    return false;
  }
}

boolean syncNTP() {
  Serial.println("\n--- Syncing NTP ---");

  // Try primary NTP server
  Serial.printf("Trying primary NTP server: %s\n", ntpServer);
  configTime(timezoneOffset, 0, ntpServer);

  int attempts = 0;
  time_t t = time(nullptr);

  while (t < 24 * 3600 && attempts < 15) {
    delay(500);
    t = time(nullptr);
    attempts++;
    Serial.printf("  Attempt %d/15\n", attempts);
  }

  if (t > 24 * 3600) {
    Serial.println("NTP sync successful with primary server.");
    Serial.printf("  Time: %s", ctime(&t));
    return true;
  }

  // Primary failed, try fallback
  Serial.printf("\nPrimary failed. Trying fallback: %s\n", ntpServerFallback);
  configTime(timezoneOffset, 0, ntpServerFallback);

  attempts = 0;
  t = time(nullptr);

  while (t < 24 * 3600 && attempts < 15) {
    delay(500);
    t = time(nullptr);
    attempts++;
    Serial.printf("  Attempt %d/15\n", attempts);
  }

  if (t > 24 * 3600) {
    Serial.println("NTP sync successful with fallback server.");
    Serial.printf("  Time: %s", ctime(&t));
    return true;
  } else {
    Serial.println("Both NTP servers failed.");
    return false;
  }
}