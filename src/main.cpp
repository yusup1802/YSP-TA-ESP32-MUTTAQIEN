#include <Arduino.h>
#include <Config.h>
#include <Sensor.h>
#include <Json.h>
#include <Lcd/LcdDisplayI2c.h>

void setup() {
	Serial.begin(115200);
  Serial.println("Start setup");
  Serial.println("1. setupButtons()");
  setupButtons();
  
  Serial.println("2. connectWifi()");
  
  SetupMfrc522();
  
  Serial.println("4. CheckMfrc522()");
  CheckMfrc522();
  
  Serial.println("5. setupLCD()");
  setupLCD();
  connectWifi("Bheka funk", "FunkFunk");

  Serial.println("6. homeLcd()");
  homeLcd();

  Serial.println("Setup done!");
}

void loop()
{
	bool error = CheckMfrc522();
   digitalWrite(ledBuildInEsp32 , error ? LOW : HIGH);

  if (!rfidRead) {
    String myRFID = detectAndSaveRFID();

    if (myRFID != "") {
      storedRFID = myRFID;
      rfidRead = true;
      Serial.print("RFID Terdeteksi dan Disimpan: ");
      Serial.println(storedRFID);
    }
  }

	if(rfidRead){
		if (digitalRead(downIndex) == HIGH){
			nextItem();
			delay(200);
		}

		if (digitalRead(upIndex) == HIGH){
			prevItem();
			delay(200);
		}

		if (digitalRead(nextMenu) == HIGH ) {
      navigateAndExecuteMenuAction();
      delay(300);
    }

		if (digitalRead(prevMenu) == HIGH) {
			currentMenu = "main";
			selectedIndex = 0;
			page = 0;
			loadCurrentMenu();
			updateDisplay(doc, page, selectedIndex, itemsPerPage);
		}
	}
}
