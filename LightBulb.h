#ifndef LIGHT_BULB_H
#define LIGHT_BULB_H
#pragma once

class LightBulb : public Service::LightBulb {
  public:
    SpanCharacteristic *power;
    int outputPin;
    int inputPin;
    bool lastSwitchState;
    unsigned long t1;
    bool newState = false;
    int currentState;

    LightBulb(int outPin, int inPin, const char* name) : Service::LightBulb() {
      new Characteristic::Name(name);  // ✅ assign name here
      outputPin = outPin;
      inputPin = inPin;

      power = new Characteristic::On();
      //new Characteristic::Name(name);      // 🔹 Add custom name

      pinMode(outputPin, OUTPUT);
      digitalWrite(outputPin, HIGH);  // RELAY OFF initially // CHANGE (=HIGH) IF TRIGGER LOW LEVEL  OR (=LOW) IF TRIGGER HIGH LEVEL

      pinMode(inputPin, INPUT_PULLUP);
      lastSwitchState = digitalRead(inputPin);
    }

    boolean update() override { // on/off by Apple Home
      digitalWrite(outputPin, power->getNewVal() ? LOW : HIGH); // CHANGE (=LOW : HIGH) IF TRIGGER LOW LEVEL OR (=HIGH : LOW) IF TRIGGER HIGH LEVEL
      return true;
    }

    void poll() {   // On/Off by toggle switch
      currentState = digitalRead(inputPin); // read state of toggle sw
      if (currentState != lastSwitchState) {
          lastSwitchState = currentState;
          newState = (currentState == LOW);  

          if (power && power->getVal() != newState ) { 
            t1 = millis(); // debug duration to connect homekit  
            digitalWrite(outputPin, newState ? LOW : HIGH); // CHANGE (=LOW : HIGH) IF TRIGGER LOW LEVEL OR (=HIGH : LOW) IF TRIGGER HIGH LEVEL
            power->setVal(newState);
            Serial.printf("Time for setValue + update: %lu ms\n", millis() - t1);// debug duration to connect homekit         
          } else if (!power) {
            Serial.println("error: power is null");
          }
      }
    } // end of void poll();
};
#endif
