/*
- Version 1.0: development from HOMEKIT8, AN ACCESSORY APPLE HOMEKIT FOR A TYPICAL BEDROOM WITH
1 OUTPUT MAIN LIGHT, 1 OUTPUT BED LIGHT, 1 ROOM SENSORS & 2 INPUT TOGGLE SWITCHES 
FOR TRIGGER LOW LEVEL (MODULE 2 RELAY TRIGGER LOW LEVEL)
change from esp32 s3 supermini to esp32 dev
1st pin table for esp32 s3 supermini: output is 10 & 11; input is 12 & 13; I2c is 4&5; 
2nd pin table for esp32 dev: output is 13 & 27; input is 18 & 19; I2c is xxx 

*/

#include <HomeSpan.h>
#include "LightBulb.h"  // 👈 Include the accessory classes

// Pin assignments for each light
#define LIGHT1_OUT 13
#define LIGHT2_OUT 27
#define LIGHT1_IN   18
#define LIGHT2_IN   19

const int SW_INTERVAL= 100;  

LightBulb *light1, *light2, *light3;

// -------- Setup --------
void setup() {
  Serial.begin(115200);
  // // Optional diagnostics
  // Serial.printf("Reset reason: %d\n", esp_reset_reason());
  // Serial.printf("Free heap: %d\n", ESP.getFreeHeap());
  // Serial.printf("Min heap: %d\n", ESP.getMinFreeHeap());
  delay(100);

  //homeSpan.setLogLevel(1);
  homeSpan.setStatusPin(2);
  homeSpan.begin(Category::Bridges, "Main BedRoom Bridge", "PhamKS");
  // -------- Single Device with Multiple Services --------
  new SpanAccessory();// ONE device in HomeKit
    new Service::AccessoryInformation();
      new Characteristic::Name("");
      new Characteristic::Identify();

// Lights
    light1 = new LightBulb(LIGHT1_OUT, LIGHT1_IN,"First Light");
    light2 = new LightBulb(LIGHT2_OUT, LIGHT2_IN,"Second light");
    //light3 = new LightBulb(LIGHT3_OUT, LIGHT3_IN,"Third light");
}

// -------- Loop --------
void loop() {
  homeSpan.poll();

  static unsigned long lastSWPoll = 0;
  if (millis() - lastSWPoll >= SW_INTERVAL) {
    lastSWPoll = millis();
    light1->poll();
    light2->poll();
    //light3->poll();
  }
}


