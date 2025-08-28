#include "Json.h"

// ========= JSON MENU =========
const char* jsonListMain = R"([
	{ "action": "Scan Kehadiran" },
	{ "action": "Scan Kartu" },
	{ "action": "Scan Tambah User" },
  { "action": "Quit" }
])";

bool parseJsonData(const char* json, JsonDocument& doc) {
  DeserializationError error = deserializeJson(doc, json);
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.c_str());
    return false;
  }
  return true;
}
