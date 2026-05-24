#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 22

const String myUID = "42DBA68F";

MFRC522 rfid(SS_PIN, RST_PIN);

const int microSwitch = 4;

const int greenLED = 33;
const int redLED = 25;
const int blueLED = 32;

const int freq = 5000;
const int resolution = 8;

bool cardRead = false;

void setColor(int r, int g, int b) {
  ledcWrite(redLED, r);
  ledcWrite(greenLED, g);
  ledcWrite(blueLED, b);
}

void setup() {
  pinMode(microSwitch, INPUT_PULLUP);

  Serial.begin(9600);

  ledcAttach(redLED, freq, resolution);
  ledcAttach(greenLED, freq, resolution);
  ledcAttach(blueLED, freq, resolution);

  SPI.begin(18, 19, 23, 5);
  rfid.PCD_Init();

  Serial.println("Aproxime uma tag...");
}

void loop() {

  int state = digitalRead(microSwitch);

  if(state == HIGH && cardRead == false) {
    setColor(0,0,0);
  }

  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      uid += "0";
    }

    uid += String(rfid.uid.uidByte[i], HEX);
  }

  uid.toUpperCase();
  cardRead = true;

  Serial.println(uid);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  if (cardRead && myUID == uid) {
    setColor(0, 0, 255);
  } else {
    setColor(255, 0, 0);
  }

  unsigned long initialTime = millis();

  while(millis() - initialTime < 5000) {
    if(digitalRead(microSwitch) == LOW) {
      setColor(0,255,0);
      break;
    } else {
      cardRead = false;
    }
  }

  delay(50);
}