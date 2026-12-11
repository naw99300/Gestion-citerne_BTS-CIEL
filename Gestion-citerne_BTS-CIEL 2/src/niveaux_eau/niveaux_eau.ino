/*
  Gestion des niveaux d'eau (ESP32-S3)

  Les 3 interrupteurs simulent 3 capteurs de niveau d'eau.
  Interrupteur fermé = seuil atteint.

  Nombre de seuils atteints :
    0 -> "NIVEAU NORMAL"    : tout éteint
    1 -> "NIVEAU 1"         : pompe 1
    2 -> "NIVEAU 2"         : pompes 1 et 2
    3 -> "NIVEAU CRITIQUE"  : pompes 1 et 2 + LED clignotante + buzzer

  Bibliothèque requise : LiquidCrystal I2C (Frank de Brabander)
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- BROCHES ----------
const int SW1_PIN    = 1;   // capteur de niveau 1
const int SW2_PIN    = 37;  // capteur de niveau 2
const int SW3_PIN    = 21;  // capteur de niveau 3

const int RELAY1_PIN = 8;   // relais 1 -> pompe 1
const int RELAY2_PIN = 3;   // relais 2 -> pompe 2

const int ALARM_PIN  = 5;   // LED + buzzer (même broche sur le schéma)

const int SDA_PIN    = 13;
const int SCL_PIN    = 14;

// Relais "trigger high"
const int RELAY_ON  = HIGH;
const int RELAY_OFF = LOW;

// Clignotement : 1 clignotement par seconde (500 ms allumé / 500 ms éteint)
const unsigned long BLINK_HALF_PERIOD = 500;

LiquidCrystal_I2C lcd(0x27, 16, 2);

int lastLevel = -1;
bool blinkState = false;
unsigned long lastBlink = 0;

void showLevel(int level) {
  lcd.clear();
  lcd.setCursor(0, 0);
  switch (level) {
    case 0: lcd.print("NIVEAU NORMAL");   break;
    case 1: lcd.print("NIVEAU 1");        break;
    case 2: lcd.print("NIVEAU 2");        break;
    case 3: lcd.print("NIVEAU CRITIQUE"); break;
  }
  lcd.setCursor(0, 1);
  lcd.print("P1:");
  lcd.print(level >= 1 ? "ON " : "OFF");
  lcd.print(" P2:");
  lcd.print(level >= 2 ? "ON" : "OFF");
}

void setup() {
  Serial.begin(115200);

  pinMode(SW1_PIN, INPUT_PULLUP);
  pinMode(SW2_PIN, INPUT_PULLUP);
  pinMode(SW3_PIN, INPUT_PULLUP);

  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  digitalWrite(RELAY1_PIN, RELAY_OFF);
  digitalWrite(RELAY2_PIN, RELAY_OFF);

  pinMode(ALARM_PIN, OUTPUT);
  digitalWrite(ALARM_PIN, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);
  lcd.init();
  lcd.backlight();
}

void loop() {
  // Nombre de seuils atteints (interrupteur fermé vers GND = LOW)
  int level = 0;
  if (digitalRead(SW1_PIN) == LOW) level++;
  if (digitalRead(SW2_PIN) == LOW) level++;
  if (digitalRead(SW3_PIN) == LOW) level++;

  // Pompes
  digitalWrite(RELAY1_PIN, level >= 1 ? RELAY_ON : RELAY_OFF);
  digitalWrite(RELAY2_PIN, level >= 2 ? RELAY_ON : RELAY_OFF);

  // Affichage (uniquement quand le niveau change)
  if (level != lastLevel) {
    showLevel(level);
    Serial.printf("Niveau = %d\n", level);
    lastLevel = level;
  }

  // LED clignotante + buzzer en niveau critique
  if (level == 3) {
    unsigned long now = millis();
    if (now - lastBlink >= BLINK_HALF_PERIOD) {
      lastBlink = now;
      blinkState = !blinkState;
      if (blinkState) tone(ALARM_PIN, 1000);
      else { noTone(ALARM_PIN); digitalWrite(ALARM_PIN, LOW); }
    }
  } else {
    blinkState = false;
    noTone(ALARM_PIN);
    digitalWrite(ALARM_PIN, LOW);
  }

  delay(10);
}
