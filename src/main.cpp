#include <Arduino.h>
#include <CAN.h>

#define TX_GPIO_NUM 18
#define RX_GPIO_NUM 4

void setup()
{
  Serial.begin(115200);
  Serial.println("Emission CAN (Test Oscillo)");
  
  CAN.setPins(RX_GPIO_NUM, TX_GPIO_NUM);
  
  if (!CAN.begin(250E3))
  {
    Serial.println("Starting CAN failed!");
    while (1);
  }
}

void loop()
{
  Serial.print("Sending packet... ");
  
  CAN.beginPacket(0x123);
  CAN.write('A');
  CAN.write('B');
  CAN.endPacket();
  
  Serial.println("done");
  delay(1000);
}