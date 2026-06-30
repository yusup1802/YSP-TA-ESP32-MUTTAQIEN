#include "Config.h"

const int nextMenu = 33;
const int upIndex = 25;
const int downIndex = 27;
// const int prevMenu = 26;
const int ledBuildInEsp32 = 2;

void setupButtons()
{
  // pinMode(prevMenu, INPUT);
  pinMode(downIndex, INPUT);
  pinMode(upIndex, INPUT);
  pinMode(nextMenu, INPUT);
  pinMode(ledBuildInEsp32, OUTPUT);
}
