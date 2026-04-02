#include <Arduino.h>
#include <time.h>
#include <sys/time.h>

#include "NixieTester_driver.h"
#include "wifi_setup.h"


const char* ssid      = "xxxxxxxxxx";
const char* password  = "xxxxxxxxxx";
const char* hostname  = "nixie-clock";
const char* ntpServer = "192.168.0.1";
const char* ntpServerFallback = "pool.ntp.org";
const long timezoneOffset = 3600;

boolean nixieDisplayArray[40];


void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n\n========================================");
  Serial.println("      Nixie Clock Starting");
  Serial.println("========================================");

  // Initialize GPIO pins
  pinMode(EN, OUTPUT);
  pinMode(CLK, OUTPUT);
  pinMode(DIN, OUTPUT);

  // Set pins to LOW at boot
  digitalWrite(EN, LOW);
  digitalWrite(CLK, LOW);
  digitalWrite(DIN, LOW);

  // For analog seconds dial
  //pinMode(PWM_PIN, OUTPUT);
  //analogWriteFreq(1000);
  //analogWriteRange(1023);

  // Clear the display array before any shift operations
  for (int i = 0; i < 40; i++) {
    nixieDisplayArray[i] = 0;
  }
  delay(100);
  clearDisplay();
  Serial.println("Display cleared (OFF)");

  // Attempt WiFi connection
  boolean wifiConnected = connectToWiFi();

  // Try NTP sync only if WiFi connected
  if (wifiConnected) {
    delay(2000);  // Give WiFi time to stabilize
    if (syncNTP()) {
      Serial.println("\nSetup successful - displaying time");
      delay(500);
      displayTime(12, 0);
    } else {
      Serial.println("\nNTP sync failed - showing 12:00");
      delay(500);
      displayTime(12, 0);
    }
  } else {
    Serial.println("\nWiFi failed - display stays OFF");
  }

  Serial.println("\n========================================");
  Serial.println("      Setup Complete!");
  Serial.println("========================================\n");
}

void loop() {
  time_t t = time(nullptr);
  struct tm* timeinfo = localtime(&t);
  byte hours = timeinfo->tm_hour;
  byte minutes = timeinfo->tm_min;

  displayTime(hours, minutes);
  delay(1000);
}
