#include <Arduino.h>
#include "sensor.h"
#include "Json.h"
#include "Lcd/LcdDisplayI2c.h"
#include "Config.h"
LiquidCrystal_I2C lcd(0x27, 20, 4);
JsonDocument doc;
//--
bool rfidRead = false;
String storedRFID = "";
String currentMenu = "main";
int menuLevel = 0;

int selectedIndex = 0;
int page = 0;
const int itemsPerPage = 4;

//--
void setupLCD()
{
	lcd.init();
	lcd.backlight();
}

void homeLcd()
{
	lcd.clear();
	lcd.setCursor(3, 0);
	lcd.print("Selamat datang");
	lcd.setCursor(1, 1);
	lcd.print("Silahkan scan RFID");
	lcd.setCursor(2, 3);
	lcd.print("--Terima kasih--");
}

void updateDisplay(JsonDocument &doc, int page, int selectedIndex, int itemsPerPage)
{
	if (!doc.is<JsonArray>())
	{
		Serial.println("Error: doc is not a JsonArray");
		return;
	}

	JsonArray array = doc.as<JsonArray>();
	lcd.clear();

	int startIdx = page * itemsPerPage;
	int endIdx = min(startIdx + itemsPerPage, (int)array.size());

	for (int i = startIdx; i < endIdx; i++)
	{
		JsonObject item = array[i];

		lcd.setCursor(0, i - startIdx);
		lcd.print(i == selectedIndex ? ">" : " ");
		lcd.print(item["action"].as<const char *>());
	}
}

// ========= FUNGSI MENU =========
void loadCurrentMenu()
{
	if (currentMenu == "main")
	{
		parseJsonData(jsonListMain, doc);
	}
	// else if (currentMenu == "RFID Scan") {
	//   parseJsonData(jsonPublish, doc);
	// } else if (currentMenu == "Absen kehadiran") {
	//   parseJsonData(jsonAbsen, doc);
	// }
}

void navigateAndExecuteMenuAction()
{
	JsonArray array = doc.as<JsonArray>();
	JsonObject obj = array[selectedIndex];
	const char *action = obj["action"];

	if (strcmp(action, "Quit") == 0)
	{
		storedRFID = "";
		rfidRead = false;
		homeLcd();
	}

	Serial.print("Menjalankan aksi submenu: ");
	Serial.println(action);

	// Tambahkan aksi sesuai kebutuhan kamu di sini
	if (strcmp(action, "Scan Kehadiran") == 0)
	{
		Serial.println("Memulai pemindaian RFiD...");
		lcd.clear();
		lcd.setCursor(6, 1);
		lcd.print("Silahkan");
		lcd.setCursor(3, 2);
		lcd.print("Scan Kehadiran");
		if (!mfrc522.PICC_IsNewCardPresent())
			return;
		if (!mfrc522.PICC_ReadCardSerial())
			return;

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
			// loadCurrentMenu();
			// updateDisplay(doc, page, selectedIndex, itemsPerPage);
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
			lcd.setCursor(3, 0);
			lcd.print("Gagal mengisi");
			lcd.setCursor(2, 1);
			lcd.print("Absen kehadiran");
			lcd.setCursor(5, 2);
			lcd.print("respon: ");
			lcd.print(httpResponseCode);
			delay(3000);
			// loadCurrentMenu();
			// updateDisplay(doc, page, selectedIndex, itemsPerPage);
			lcd.clear();
			lcd.setCursor(6, 1);
			lcd.print("Silahkan");
			lcd.setCursor(3, 2);
			lcd.print("Scan Kehadiran");
			http.end();
		}
	}
	else if (strcmp(action, "Scan Kartu") == 0)
	{
		Serial.println("Scan Tambah User");
		lcd.clear();
		lcd.setCursor(0, 0);
		lcd.print("Scan Kartu");
		if (!mfrc522.PICC_IsNewCardPresent())
			return;
		if (!mfrc522.PICC_ReadCardSerial())
			return;

		String rfidID = "";
		for (byte i = 0; i < mfrc522.uid.size; i++)
		{
			rfidID += String(mfrc522.uid.uidByte[i], HEX);
		}

		mfrc522.PICC_HaltA();
		mfrc522.PCD_StopCrypto1();

		lcd.clear();
		lcd.setCursor(0, 0);
		lcd.print("RFID:");
		lcd.print(rfidID);
		delay(1000);
		lcd.clear();
		lcd.setCursor(0, 0);
		lcd.print("Scan Kartu");
	}
	else if (strcmp(action, "Scan Tambah User") == 0)
	{
		Serial.println("Scan Tambah User");
		lcd.clear();
		lcd.setCursor(0, 0);
		lcd.print("Scan Tambah User");
		if (!mfrc522.PICC_IsNewCardPresent())
			return;
		if (!mfrc522.PICC_ReadCardSerial())
			return;

		String rfidID = "";
		for (byte i = 0; i < mfrc522.uid.size; i++)
		{
			rfidID += String(mfrc522.uid.uidByte[i], HEX);
		}

		mfrc522.PICC_HaltA();
		mfrc522.PCD_StopCrypto1();

		HTTPClient http;
		http.begin(endpointBackend + "/rfid");
		http.addHeader("Content-Type", "application/json");

		String requestBody = "{\"rfid\":\"" + rfidID + "\"}";
		int httpResponseCode = http.POST(requestBody);

		Serial.print("HTTP Response code: ");
		Serial.println(httpResponseCode);

		if (httpResponseCode > 0)
		{
			if (httpResponseCode == 200)
			{
				String response = http.getString();
				Serial.println("Respon: " + response);

				JsonDocument jsonData;
				const char *message = "";
				DeserializationError error = deserializeJson(jsonData, response);

				if (!error)
				{
					message = jsonData["message"] | "";
				}

				lcd.clear();
				lcd.setCursor(0, 0);
				lcd.print("message: ");
				lcd.setCursor(0, 1);
				lcd.print(message);

				delay(4000);
				http.end();
			}
			else
			{
				unsigned long start = millis();
				bool alreadyShown = false;

				while (millis() - start < 5000)
				{
					if (!alreadyShown)
					{
						lcd.clear();
						lcd.setCursor(0, 0);
						lcd.print("RFID tidak");
						lcd.setCursor(0, 1);
						lcd.print("dikenali server");

						alreadyShown = true;
					}
				}
				homeLcd();
				Serial.println("Server merespon, tapi bukan 200");
				Serial.println(http.getString());
			}
		}
		else
		{
			Serial.println("❌ Gagal mengirim data ke server.");
			lcd.clear();
			lcd.setCursor(0, 0);
			lcd.print("Server Offline!");
			lcd.setCursor(0, 1);
			lcd.print("Coba lagi...");
			delay(5000);
			homeLcd();
			Serial.println(http.errorToString(httpResponseCode).c_str());
		}
		http.end();
		delay(1000);
		lcd.clear();
		lcd.setCursor(0, 0);
		lcd.print("Scan Tambah User");
	}
}
