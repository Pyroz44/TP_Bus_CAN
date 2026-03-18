#include <Arduino.h>
#include <CAN.h>
#include <Wire.h>
#include "rgb_lcd.h"

// Configuration des broches
#define TX_GPIO_NUM 18
#define RX_GPIO_NUM 4
#define SDA_LCD 15
#define SCL_LCD 5

// Broches des boutons
#define BP0_PIN 0   // Bouton Vert
#define BP1_PIN 2   // Bouton Rouge
#define BP2_PIN 12  // Bouton Bleu

rgb_lcd lcd;

// Fonction pour envoyer l'ordre de couleur à TOUT le bus
void diffuserCouleur(uint8_t r, uint8_t g, uint8_t b, const char* nomCouleur) {
  CAN.beginPacket(0x100);
  CAN.write(r);
  CAN.write(g);
  CAN.write(b);
  CAN.endPacket();
  
  Serial.printf("DEMANDE RESEAU : Couleur %s envoyée !\n", nomCouleur);
}

void setup() {
  Serial.begin(115200);
  
  // Configuration des entrées
  pinMode(BP0_PIN, INPUT_PULLUP);
  pinMode(BP1_PIN, INPUT_PULLUP);
  pinMode(BP2_PIN, INPUT_PULLUP);
  
  // LCD sur 15/5
  Wire.begin(SDA_LCD, SCL_LCD); 
  lcd.begin(16, 2);
  lcd.setRGB(255, 255, 255);
  lcd.print("Bus CAN Connecte");

  CAN.setPins(RX_GPIO_NUM, TX_GPIO_NUM);
  if (!CAN.begin(250E3)) {
    Serial.println("Erreur CAN !");
    while (1);
  }
}

void loop() {
  // --- A. ECOUTE DU BUS ---
  int packetSize = CAN.parsePacket();
  if (packetSize) {
    long id = CAN.packetId();
    if (id == 0x100 && packetSize >= 3) {
      uint8_t r = CAN.read();
      uint8_t v = CAN.read();
      uint8_t b = CAN.read();
      
      lcd.setRGB(r, v, b);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("COMMANDE BUS:");
      lcd.setCursor(0, 1);
      lcd.printf("R:%d V:%d B:%d", r, v, b);
    }
  }

  // --- B. EMISSION ---
  
  if (digitalRead(BP0_PIN) == LOW) { // BP0 -> VERT
    diffuserCouleur(0, 255, 0, "VERTE"); 
    delay(300); 
  }

  if (digitalRead(BP1_PIN) == LOW) { // BP1 -> ROUGE
    diffuserCouleur(255, 0, 0, "ROUGE"); 
    delay(300); 
  }

  if (digitalRead(BP2_PIN) == LOW) { // BP2 -> BLEU
    diffuserCouleur(0, 0, 255, "BLEUE"); 
    delay(300); 
  }
}