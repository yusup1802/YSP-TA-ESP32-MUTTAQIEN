#ifndef CONFIG_H
#define CONFIG_H

#include <WiFi.h>
#include <HTTPClient.h>

extern HTTPClient http;
// extern const int prevMenu;
extern const int downIndex;
extern const int upIndex;
extern const int nextMenu;
extern const int ledBuildInEsp32;
extern const String endpointBackend;

void setupButtons();
void connectWifi(const char *ssid, const char *password);

#endif
