#include "Sensor.h"
#include "Lcd/LcdDisplayI2c.h"
#include "Config.h"

MFRC522 mfrc522(SS_PIN, RST_PIN);
#include <HTTPClient.h>
#include "Json.h"
void SetupMfrc522() {
  SPI.begin(18, 19, 23, SS_PIN); // SCK=18, MISO=19, MOSI=23, SS=5
  mfrc522.PCD_Init();
}

bool CheckMfrc522() {
  // Serial.println(F("*****************************"));
  // Serial.println(F("MFRC522 Digital self test"));
  // Serial.println(F("*****************************"));
  // mfrc522.PCD_DumpVersionToSerial();
  // Serial.println(F("-----------------------------"));
  // Serial.println(F("Only known versions supported"));
  // Serial.println(F("-----------------------------"));
  // Serial.println(F("Performing test..."));
  bool result = mfrc522.PCD_PerformSelfTest(); // perform the test
  // Serial.println(F("-----------------------------"));
  // Serial.print(F("Result: "));
  if (result){
		// Serial.println(F("OK"));
		 return true;
	}
  else{
    // Serial.println(F("DEFECT or UNKNOWN"));
		 return false;
	}
}

void showRFID()
{
	String rfidID = detectAndSaveRFID();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RFID ID: ");
  lcd.print(storedRFID);
  delay(2000); // Tunggu 2 detik untuk menampilkan RFID ID sebelum menampilkan sensor
}

String detectAndSaveRFID() {
	if (!mfrc522.PICC_IsNewCardPresent()) return "";
  if (!mfrc522.PICC_ReadCardSerial()) return "";

  String rfidID = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    rfidID += String(mfrc522.uid.uidByte[i], HEX);
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

	lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RFID Terdeteksi");
  lcd.setCursor(0, 1);
  lcd.print("Memproses...");

  HTTPClient http;
  http.begin(endpointBackend+"/rfid-guru");
  http.addHeader("Content-Type", "application/json");

  String requestBody = "{\"rfid\":\"" + rfidID + "\"}";
  int httpResponseCode = http.POST(requestBody);

  Serial.print("HTTP Response code: ");
  Serial.println(httpResponseCode);


  if (httpResponseCode > 0) {
    if (httpResponseCode == 200) {
			String response = http.getString();
			Serial.println("Respon: " + response);

			JsonDocument jsonData;
			const char* namaGuru = "";
			const char* rfidServer = "";
			DeserializationError error = deserializeJson(jsonData, response);

			if (!error) {
				namaGuru = jsonData["nama"] | "";
				rfidServer = jsonData["rfid"] | "";
			}

			lcd.clear();
			lcd.setCursor(0, 0);
			lcd.print("Nama: ");
			lcd.setCursor(0, 1);
			lcd.print(namaGuru);

			delay(4000);
			loadCurrentMenu();
			updateDisplay(doc, page, selectedIndex, itemsPerPage);
      http.end();
      return rfidID;
    } else {
			unsigned long start = millis();
			bool alreadyShown = false;

			while (millis() - start < 4000) {
				if (!alreadyShown) {
					lcd.clear();
					lcd.setCursor(0, 0);
					lcd.print("RFID tidak");
					lcd.setCursor(0, 1);
					lcd.print("dikenali server");

					alreadyShown = true;
				}
			}
			homeLcd();
			Serial.println("⚠️ Server merespon, tapi bukan 200/201.");
			Serial.println(http.getString());
    }
  } else {
    Serial.println("❌ Gagal mengirim data ke server.");
		lcd.clear();
		lcd.setCursor(0, 0);
		lcd.print("Server Offline!");
		lcd.setCursor(0, 1);
		lcd.print("Coba lagi...");
		delay(5000); // tampilkan pesan selama 5 detik
		homeLcd();
    Serial.println(http.errorToString(httpResponseCode).c_str());
  }
  http.end();
  return "";
}
