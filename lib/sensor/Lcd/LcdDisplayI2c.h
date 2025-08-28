#ifndef LCDDISPLAY_H
#define LCDDISPLAY_H

#include <LiquidCrystal_I2C.h>
#include "Json.h"
extern LiquidCrystal_I2C lcd;

extern bool rfidRead;
extern String storedRFID;
extern String currentMenu;
extern int menuLevel;

extern int selectedIndex;
extern int page;
extern const int itemsPerPage;


void homeLcd();
void loadCurrentMenu();
void updateDisplay(JsonDocument& doc, int page, int selectedIndex, int itemsPerPage);
void navigateAndExecuteMenuAction();
#endif
