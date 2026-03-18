#include <Arduino.h>
#include <CAN.h>
#include <Wire.h>
#include "rgb_lcd.h"

// Configuration des broches
#define TX_GPIO_NUM 18
#define RX_GPIO_NUM 4
#define SDA_LCD 15
#define SCL_LCD 5

// Broches des boutons poussoirs
#define BP0_PIN 0
#define BP1_PIN 2

rgb_lcd lcd;

// Fonction pour envoyer une trame de couleur sur le bus
void envoyerCouleurCAN(uint8_t r, uint8_t g, uint8_t b) {
  CAN.beginPacket(0x100); // ID standard 0x100 
  CAN.write(r);           // Octet 1 : Rouge
  CAN.write(g);           // Octet 2 : Vert
  CAN.write(b);           // Octet 3 : Bleu
  CAN.endPacket();
  Serial.printf("Envoi CAN ID 0x100 -> R:%d V:%d B:%d\n", r, g, b);
}

void setup() {
  Serial.begin(115200);
  
  // Configuration des boutons en entrée
  pinMode(BP0_PIN, INPUT_PULLUP);
  pinMode(BP1_PIN, INPUT_PULLUP);
  
  // Initialisation LCD sur tes broches spécifiques
  Wire.begin(SDA_LCD, SCL_LCD); 
  lcd.begin(16, 2);
  lcd.setRGB(255, 255, 255);
  lcd.print("Reseau CAN Actif");

  // Initialisation du bus CAN à 250 kbps
  CAN.setPins(RX_GPIO_NUM, TX_GPIO_NUM);
  if (!CAN.begin(250E3)) {
    Serial.println("Erreur de démarrage CAN !");
    while (1);
  }
}

void loop() {
  // --- 1. ECOUTE DU RESEAU (Réception) ---
  int packetSize = CAN.parsePacket();
  if (packetSize) {
    long id = CAN.packetId();
    if (id == 0x100 && packetSize >= 3) {
      uint8_t r = CAN.read();
      uint8_t v = CAN.read();
      uint8_t b = CAN.read();
      
      lcd.setRGB(r, v, b); // Change le rétroéclairage
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Trame Distante:");
      lcd.setCursor(0, 1);
      lcd.printf("R:%d V:%d B:%d", r, v, b);
    }
  }

  // --- 2. ACTIONS BOUTONS (Émission) ---
  // Si BP0 est pressé -> On envoie du VERT
  if (digitalRead(BP0_PIN) == LOW) { 
    envoyerCouleurCAN(0, 255, 0); 
    delay(300); // Anti-rebond
  }

  // Si BP1 est pressé -> On envoie du ROUGE
  if (digitalRead(BP1_PIN) == LOW) {
    envoyerCouleurCAN(255, 0, 0); 
    delay(300); // Anti-rebond
  }
}