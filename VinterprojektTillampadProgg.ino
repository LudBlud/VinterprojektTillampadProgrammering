/*
Title: Vinterprojekt Tillämpad Programmering
Author: Ludvig Overland
Date: Work Start: 27/11-2025
      Work End: 27/1-2026
Description:
  A school project in where I will use a RFID-reader/writer 
  coupled with a motion sensor and other various componenents
  to create a functioning alarm system which is activated/
  deactivated by an RFID-card
*/

//Including neccessary libraries

#include "U8glib.h"
#include "Servo.h"
#include <MFRC522.h>
#include <SPI.h>
//No library needed for motion sensor as it simply outputs HIGH or LOW: wether it detects motion or not


U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);  // Instance for the OLED screen
Servo myservo;                                  // Instance for the servo motor

//RFID-pins - apparently all are written in the wrong way and some arent neccessary, i will comment those
#define RST_PIN 9
#define NSS_PIN 10
MFRC522 mfrc522(NSS_PIN, RST_PIN);  // Instance for the rfid-reader


//OLED-pins - apparently not needed so i will comment this
//const int oled_SCL_pin = A5;
//const int oled_SDA_pin = A4;

//Servo-pins
const int servo_pin = 6;

//Other pins
const int pir_pin = 2;
const int buzzer_pin = 5;

//Variables
bool alarmEnabled = false;
bool motionState = false;
int val = 0;

// Authorized RFID card:
byte authorizedUID[4] = { 0x0A, 0x91, 0x88, 0xBD };


void setup() {
  //PINMODES
  pinMode(2, INPUT);
  pinMode(5, OUTPUT);
  myservo.attach(servo_pin);


  //RFID
  SPI.begin();
  mfrc522.PCD_Init();

  Serial.begin(9600);
  u8g.setFont(u8g_font_unifont);
}

void loop() {
  // put your main code here, to run repeatedly:
  checkRFID();
  motionSensor();
  oledDraw();
  servoFunction();
  Serial.println(alarmEnabled);
}


void motionSensor() {
  val = digitalRead(pir_pin);

  if (alarmEnabled && val == HIGH) {
    tone(buzzer_pin, 1000);  // continuous sound

    if (!motionState) {
      Serial.println("Motion detected");
      motionState = true;
    }
  }


  if (!alarmEnabled) {
    noTone(buzzer_pin);

    if (motionState) {
      Serial.println("Alarm disabled");
      motionState = false;
    }
  }
}

void checkRFID() {
  // Check if a new RFID tag is present
  if (!mfrc522.PICC_IsNewCardPresent()) { 
    Serial.println("no card");
    return;
  }
  if (!mfrc522.PICC_ReadCardSerial()){ 
    Serial.println(" card read");
    return;
  }

  // Compare scanned card UID with the authorized UID
  bool match = true;
  for (byte i = 0; i < 4; i++) {
    if (mfrc522.uid.uidByte[i] != authorizedUID[i]) {
      match = false;
    }
  }

  // If the correct card is used, toggle the alarm
  if (match) {
    alarmEnabled = !alarmEnabled;


    Serial.print("RFID toggled alarm: ");
    Serial.println(alarmEnabled ? "ON" : "OFF");
  } else {
    Serial.println("Unauthorized RFID card.");
  }

  // Stop reading the card
  mfrc522.PICC_HaltA();
}

void servoFunction() {
  //låser dorren om alarm satts pa
  if (alarmEnabled) {
    myservo.write(90);
  } else {
    myservo.write(0);
  }
}


void oledDraw() {
  u8g.firstPage();
  do {

    if (alarmEnabled) {
      u8g.drawStr(10, 35, "ALARM ENABLED");
    } else {
      u8g.drawStr(5, 35, "ALARM DISABLED");
    }

  } while (u8g.nextPage());
}
