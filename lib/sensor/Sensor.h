#ifndef MFRC522_H
#define MFRC522_H

#include <Arduino.h>  
#include <SPI.h>
#include <MFRC522.h>
#include <ArduinoJson.h>
extern MFRC522 mfrc522;
#define RST_PIN 15 // RST pin MFRC522 ke GPIO22
#define SS_PIN  5  // SDA pin MFRC522 ke GPIO5

String detectAndSaveRFID();
void SetupMfrc522();
bool CheckMfrc522();
void setupLCD();

void showRFID();
void nextItem();
void prevItem();
#endif
