#include "Config.h"
#include "Lcd/LcdDisplayI2c.h"

WiFiClient espClient;
const String endpointBackend = "http://192.168.100.9:3000";

void connectWifi(const char *ssid, const char *password) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi with split code");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    lcd.clear();
		lcd.setCursor(1, 1);
		lcd.print("Connecting to WiFi");
    Serial.print(".");
  }

  Serial.println("\nConnected ok!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}
