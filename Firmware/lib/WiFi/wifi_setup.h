#ifndef WIFI_SETUP_H
#define WIFI_SETUP_H

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include "../../src/hardware.h"

extern const char* ssid;
extern const char* password;
extern const char* hostname;
extern const char* ntpServer;
extern const char* ntpServerFallback;
extern const long  timezoneOffset;

extern boolean nixieDisplayArray[40];

boolean connectToWiFi(void);
boolean syncNTP(void);

#endif