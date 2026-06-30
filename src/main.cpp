#include <Arduino.h>
#include <Config.h>
#include <Sensor.h>
#include <Json.h>
#include <Lcd/LcdDisplayI2c.h>

// const char *serverUrl = endpointBackend+"/rfid-reader";

String fullUrl = String(endpointBackend) + "/rfid-reader";
const char* serverUrl = fullUrl.c_str();
unsigned long lastPoll = 0;
const unsigned long pollInterval = 5000;

enum AccessStatus
{
	IDLE,
	FREE_ACCESS,
	TEACHER_VERIFY,
	ACCESS_DENIED
};
AccessStatus status = FREE_ACCESS;
AccessStatus lastStatus = IDLE;
void pollServer();

void setup()
{
	Serial.begin(115200);
	Serial.println("Start setup");
	setupButtons();
	SetupMfrc522();
	CheckMfrc522();
	setupLCD();
	connectWifi("Bheka funk", "FunkFunk");
	// connectWifi("yusuperlangga", "12341234");
	Serial.println("Setup done!");
}

void loop()
{
	unsigned long now = millis();
	if (now - lastPoll >= pollInterval)
	{
		lastPoll = now;
		pollServer();
	}

	bool error = CheckMfrc522();
	digitalWrite(ledBuildInEsp32, error ? LOW : HIGH);

	if (status != lastStatus)
	{
		switch (status)
		{
		case FREE_ACCESS:
			rfidRead = false;
			lcd.clear();
			lcd.setCursor(6, 1);
			lcd.print("Silahkan");
			lcd.setCursor(3, 2);
			lcd.print("Scan Kehadiran");
			break;
		case TEACHER_VERIFY:
			homeLcd();
			break;
		case ACCESS_DENIED:
			rfidRead = false;
			lcd.clear();
			lcd.setCursor(3, 1);
			lcd.print("Akses ditolak!");
			break;
		default:
			rfidRead = false;
			lcd.clear();
			lcd.setCursor(0, 1);
			lcd.print("Status tidak dikenali");
			break;
		}
		lastStatus = status;
	}

	if (status == FREE_ACCESS)
	{
		if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial())
		{
			String rfidID = "";
			for (byte i = 0; i < mfrc522.uid.size; i++)
			{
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
			http.begin(endpointBackend + "/absensi");
			http.addHeader("Content-Type", "application/json");

			String requestBody = "{\"rfid\":\"" + rfidID + "\"}";
			int httpResponseCode = http.POST(requestBody);

			Serial.print("HTTP Response code: ");
			Serial.println(httpResponseCode);

			if (httpResponseCode == 200 || httpResponseCode == 201)
			{
				String response = http.getString();
				Serial.println("Respon: " + response);

				JsonDocument jsonData;
				const char *nama = "";
				DeserializationError error = deserializeJson(jsonData, response);

				if (!error)
				{
					nama = jsonData["payload"]["user"]["name"] | "";
				}

				lcd.clear();
				lcd.setCursor(0, 0);
				lcd.print("Nama: ");
				lcd.setCursor(0, 1);
				lcd.print(nama);
				if (httpResponseCode == 200)
				{
					lcd.setCursor(1, 2);
					lcd.print("Jam pulang dicatat");
				}
				else if (httpResponseCode == 201)
				{
					lcd.setCursor(1, 2);
					lcd.print("Jam hadir dicatat");
				}
				delay(4000);
				rfidRead = false;
				lcd.clear();
				lcd.setCursor(6, 1);
				lcd.print("Silahkan");
				lcd.setCursor(3, 2);
				lcd.print("Scan Kehadiran");
				http.end();
			}
			else
			{
				lcd.clear();
				lcd.setCursor(3, 1);
				lcd.print("Gagal mengisi");
				lcd.setCursor(2, 2);
				lcd.print("Absen kehadiran");
				delay(3000);
				lcd.clear();
				lcd.setCursor(6, 1);
				lcd.print("Silahkan");
				lcd.setCursor(3, 2);
				lcd.print("Scan Kehadiran");
				http.end();
			}
		}
	}
	else if (status == TEACHER_VERIFY && !rfidRead)
	{
		String myRFID  = detectAndSaveRFID();
		if (myRFID  != "")
		{
			storedRFID = myRFID ;
			rfidRead = true;
			Serial.print("RFID Guru Terdeteksi: ");
			Serial.println(storedRFID);
		}
	}

	if (rfidRead)
	{
		if (digitalRead(downIndex) == HIGH)
		{
			nextItem();
			delay(200);
		}

		if (digitalRead(upIndex) == HIGH)
		{
			prevItem();
			delay(200);
		}

		if (digitalRead(nextMenu) == HIGH)
		{
			navigateAndExecuteMenuAction();
			delay(300);
		}

		// if (digitalRead(prevMenu) == HIGH)
		// {
		// 	currentMenu = "main";
		// 	selectedIndex = 0;
		// 	page = 0;
		// 	loadCurrentMenu();
		// 	updateDisplay(doc, page, selectedIndex, itemsPerPage);
		// }
	}
}
void pollServer()
{
	if (WiFi.status() == WL_CONNECTED)
	{
		HTTPClient http;
		http.begin(serverUrl);
		int httpResponseCode = http.GET();

		if (httpResponseCode == 200)
		{
			String payload = http.getString();
			Serial.print("Response: ");
			Serial.println(payload);

			if (payload == "FREE_ACCESS")
			{
				status = FREE_ACCESS;
			}
			else if (payload == "TEACHER_VERIFY")
			{
				status = TEACHER_VERIFY;
			}
			else if (payload == "ACCESS_DENIED")
			{
				status = ACCESS_DENIED;
			}
			else
			{
				Serial.println("Status tidak dikenali");
			}
		}
		else
		{
			Serial.print("Error code: ");
			Serial.println(httpResponseCode);
		}
		http.end();
	}
	else
	{
		Serial.println("WiFi Disconnected");
	}
}
