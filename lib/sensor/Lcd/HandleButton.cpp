#include <Arduino.h>
#include "LcdDisplayI2c.h"
#include "Sensor.h"

void nextItem() {
  if (selectedIndex + 1 < doc.size()) {
    selectedIndex++;
    updateDisplay(doc, 0 , selectedIndex, 4);
    Serial.println("Next Item");
  }
}

void prevItem()
{
  if (selectedIndex > 0)
  {
    selectedIndex--;
		updateDisplay(doc, 0 , selectedIndex, 4);
    Serial.println("Previous Item");
  }
}
