/*

Matter Firmware for LaskaKit ESP Neon Shield: https://github.com/LaskaKit/ESP_Neon_Shield/blob/main/README.md
Controlled by LaskaKit ESP32 Dev Kit: https://github.com/LaskaKit/ESP32-DEVKit/blob/main/README.md
Available at https://laskakit.cz

Author: Martin Maly, https://github.com/maly

*/


// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at

//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.


// Based on code by Espressif Systems (Shanghai) PTE LTD available at https://github.com/espressif/arduino-esp32/tree/master/libraries/Matter


//#define CONFIG_ENABLE_CHIPOBLE 1


// Matter Manager
#include <Matter.h>
#include <Preferences.h>
#include "buttonEmu.h"

#include <WiFi.h>
#include "wifiCredentials.h"

//
const uint8_t MAX_LIGHT_NUMBER = 6;

// array of OnOffLight endpoints
MatterOnOffLight OnOffLight[MAX_LIGHT_NUMBER];

// all pins, one for each on-off light
uint8_t lightPins[MAX_LIGHT_NUMBER] = {12,13,14,25,26,27};  // Pins for Neon Shield

const char *lightName[MAX_LIGHT_NUMBER] = {
  "Neon 1", "Neon 2", "Neon 3", "Neon 4", "Neon 5", "Neon 6",
};

uint8_t DECOM=0;

void decomission() {
  DECOM=1;
}

void setup() {
  Serial.begin(115200); 

  buttonEmu(decomission);

  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\r\nWiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  delay(500);

  // setup all the OnOff Light endpoint and their lambda callback functions
  for (uint8_t i = 0; i < MAX_LIGHT_NUMBER; i++) {
    pinMode(lightPins[i], OUTPUT);  // set the GPIO function
    OnOffLight[i].begin(false);     // off

    OnOffLight[i].onChangeOnOff([i](bool state) -> bool {
      // Display message with the specific light name and details
      Serial.printf(
        "Matter App Control: '%s' (OnOffLight[%d], Endpoint %d, GPIO %d) changed to: %s\r\n", lightName[i], i, OnOffLight[i].getEndPointId(), lightPins[i],
        state ? "ON" : "OFF"
      );
      digitalWrite(lightPins[i],state?HIGH:LOW);

      return true;
    });
  }

  Matter.begin();

}

void loop() {

  // Check Matter Plugin Commissioning state, which may change during execution of loop()
  if (!Matter.isDeviceCommissioned()) {
    Serial.println("");
    Serial.println("Matter Node is not commissioned yet.");
    Serial.println("Initiate the device discovery in your Matter environment.");
    Serial.println("Commission it to your Matter hub with the manual pairing code or QR code");
    Serial.printf("Manual pairing code: %s\r\n", Matter.getManualPairingCode().c_str());
    Serial.printf("QR code URL: %s\r\n", Matter.getOnboardingQRCodeUrl().c_str());
    // waits for Matter Plugin Commissioning.
    uint32_t timeCount = 0;
    while (!Matter.isDeviceCommissioned()) {
      delay(100);
      if ((timeCount++ % 50) == 0) {  // 50*100ms = 5 sec
        Serial.println("Matter Node not commissioned yet. Waiting for commissioning.");
      }
    }
  } else {
    if (Matter.isDeviceConnected()) {
      Serial.println("Matter Node is commissioned and connected to the network. Ready for use.");
    } else {
      Serial.println("Matter Node is commissioned. Waiting for the network connection.");
    }
    // wait 3 seconds for the network connection
    delay(3000);
  }

  if (DECOM) {
    Serial.println("Decommissioning the Light Matter Accessory. It shall be commissioned again.");

    Matter.decommission();
    DECOM=0;
  }

  delay(100);
}
