#include <Preferences.h>
#include <Arduino.h>
#include <LiteLED.h>

#define LED_TYPE        LED_STRIP_SK6812
LiteLED myLED( LED_TYPE, 0 );

Preferences preferences;

void buttonEmu(void (*callback)(void)) {
  pinMode(2, OUTPUT);    // LaskaKit Set uSUP connector power transistor as output
  digitalWrite(2, HIGH); // Turn power ON uSUP connector

  preferences.begin("reset-button",false);
  myLED.begin(4,1);
  myLED.setPixel(0,0xff0000,1);
  
  unsigned int resetCounter = preferences.getUInt("resetCounter", 0);
  resetCounter++;
  
  if (resetCounter>4) {
    myLED.setPixel(0,0x0000ff,1);
    delay(2000);
    preferences.putUInt("resetCounter",0);
    callback();
  } else {
  preferences.putUInt("resetCounter",resetCounter);
  Serial.print("Reset counter:");
  Serial.println(resetCounter);
  delay(1000);
  }
  Serial.println("Counter reset to 0");
  preferences.putUInt("resetCounter",0);
  myLED.setPixel(0,0,1);
  digitalWrite(2, LOW);
}