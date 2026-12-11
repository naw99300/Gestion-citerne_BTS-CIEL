/*
  Test de câblage - arrosage automatique (ESP32-S3)

  Test :
    Interrupteur 1 -> active la pompe 1 (relais 1)
    Interrupteur 2 -> active la pompe 2 (relais 2)
    Interrupteur 3 -> allume LED + buzzer
  L'écran LCD affiche l'état de chaque élément.

  Bibliothèque requise : LiquidCrystal I2C (Frank de Brabander)
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- BROCHES (à vérifier selon votre schéma) ----------
const int SW1_PIN    = 1;   // interrupteur 1 (gauche)
const int SW2_PIN    = 37;  // interrupteur 2 (milieu)
const int SW3_PIN    = 21;  // interrupteur 3 (droite)

const int RELAY1_PIN = 8;   // relais 1 -> pompe 1
const int RELAY2_PIN = 3;   // relais 2 -> pompe 2

const int ALARM_PIN  = 5;   // LED + buzzer (même fil sur le schéma)

const int SDA_PIN    = 13;  // LCD I2C
const int SCL_PIN    = 14;

// Relais "trigger high" : HIGH = activé
const int RELAY_ON  = HIGH;
const int RELAY_OFF = LOW;

// LCD I2C : adresse 0x27, 16 colonnes x 2 lignes (mettre 20, 4 si besoin)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  // Interrupteurs : l'autre borne est reliée à GND -> INPUT_PULLUP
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
  lcd.setCursor(0, 0);
  lcd.print("Test arrosage");
  lcd.setCursor(0, 1);
  lcd.print("Demarrage...");
  delay(1500);
  lcd.clear();
}

void loop() {
  // Interrupteur fermé vers GND = LOW = actif
  bool sw1 = (digitalRead(SW1_PIN) == LOW);
  bool sw2 = (digitalRead(SW2_PIN) == LOW);
  bool sw3 = (digitalRead(SW3_PIN) == LOW);

  digitalWrite(RELAY1_PIN, sw1 ? RELAY_ON : RELAY_OFF);
  digitalWrite(RELAY2_PIN, sw2 ? RELAY_ON : RELAY_OFF);

  if (sw3) {
    tone(ALARM_PIN, 1000);        // buzzer + LED
  } else {
    noTone(ALARM_PIN);
    digitalWrite(ALARM_PIN, LOW);
  }

  // Affichage LCD
  lcd.setCursor(0, 0);
  lcd.print("P1:");
  lcd.print(sw1 ? "ON " : "OFF");
  lcd.print(" P2:");
  lcd.print(sw2 ? "ON " : "OFF");

  lcd.setCursor(0, 1);
  lcd.print("Alarme:");
  lcd.print(sw3 ? "ON " : "OFF");

  // Debug série
  Serial.printf("SW1=%d SW2=%d SW3=%d\n", sw1, sw2, sw3);

  delay(100);
}
