#ifndef JSON_H
#define JSON_H

#include <ArduinoJson.h>
extern JsonDocument doc;
bool parseJsonData(const char* json, JsonDocument& doc);

extern const char* jsonListAction;
extern const char* newJsonDummy;
extern const char* jsonSensor;
extern const char* jsonPublish;
extern const char* jsonAbsen ;
extern const char* jsonListMain;

//===== Start
extern bool rfidRead;
extern String storedRFID;
extern String currentMenu;
extern int menuLevel;

extern int selectedIndex;
extern int page ;
extern const int itemsPerPage;
#endif
