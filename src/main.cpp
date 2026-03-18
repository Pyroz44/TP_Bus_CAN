#include <Arduino.h>
#include <CAN.h>
#include <Wire.h>
#include "rgb_lcd.h"

// Broches CAN
#define TX_GPIO_NUM 18
#define RX_GPIO_NUM 4

// Broches I2C pour l'écran LCD
#define SDA_LCD 15
#define SCL_LCD 5

rgb_lcd lcd;

void setup() {
  Serial.begin(115200);
  
  // 1. INITIALISATION DE L'ÉCRAN SUR LES BONNES BROCHES (15 et 5)
  // On initialise le bus I2C (Wire) manuellement avant l'écran
  Wire.begin(SDA_LCD, SCL_LCD); 
  
  lcd.begin(16, 2);
  lcd.setRGB(255, 255, 255); // Écran blanc au départ
  lcd.print("CAN Ready");
  lcd.setCursor(0, 1);
  lcd.print("Pins 18/4 - 15/5");
  
  Serial.println("--- Démarrage avec broches corrigées ---");
  Serial.println("CAN: TX=18, RX=4");
  Serial.println("LCD: SDA=15, SCL=5");

  // 2. CONFIGURATION CAN
  CAN.setPins(RX_GPIO_NUM, TX_GPIO_NUM);
  if (!CAN.begin(250E3)) {
    Serial.println("Erreur : Impossible de démarrer le CAN");
    lcd.clear();
    lcd.print("CAN ERROR");
    while (1);
  }
}

void loop() {
  // Vérification de la réception d'un paquet
  int packetSize = CAN.parsePacket();
  
  if (packetSize) {
    long id = CAN.packetId();
    Serial.print("Trame reçue ID: 0x");
    Serial.println(id, HEX);

    // Question 5 : Réception couleur (ID 0x100, DLC 3)
    if (id == 0x100 && packetSize >= 3) {
      uint8_t r = CAN.read();
      uint8_t v = CAN.read();
      uint8_t b = CAN.read();
      
      lcd.setRGB(r, v, b);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Couleur CAN:");
      lcd.setCursor(0, 1);
      lcd.printf("R:%d V:%d B:%d", r, v, b);
      
      Serial.printf("LCD mis à jour -> R:%d V:%d B:%d\n", r, v, b);
    } else {
      // Nettoyage si autre ID
      while (CAN.available()) { CAN.read(); }
    }
  }

  // Petit message de vie pour Microbus toutes les 2s
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > 2000) {
    CAN.beginPacket(0x123);
    CAN.write('O'); CAN.write('K');
    CAN.endPacket();
    lastUpdate = millis();
  }
}