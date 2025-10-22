# MatterNeon

Matter firmware for [LaskaKit ESP Neon Shield](https://github.com/LaskaKit/ESP_Neon_Shield/blob/main/README.md)  
Controlled by [LaskaKit ESP32 Dev Kit](https://github.com/LaskaKit/ESP32-DEVKit/blob/main/README.md)  
Buy from [LaskaKit](https://laskakit.cz)

Licensed under the Apache License, Version 2.0  
Author: Martin Maly — https://github.com/maly

---

## Tech

- Platform: Arduino / ESP32
- Connectivity: Wi-Fi (no BLE commissioning)
- Protocol: Matter (over Wi-Fi)
- Target board: ESP32 Dev Kit + ESP Neon Shield
- Use-case: drive neon tubes as a Matter lighting device

---

## Wi-Fi setup

Before building you **must set Wi-Fi credentials** in `wifiCredentials.h`.  
This sketch does **not** use BLE commissioning, only static Wi-Fi from header.

---

## Decommissioning (factory reset)

ESP32 Dev Kit does **not** have a BOOT button.  
Instead, the decommissioning is triggered by the reset button pattern:

1. Press **RESET** 5× in a row, ~1 s between presses  
2. After each press the LED flashes **red**  
3. After the 5th press LED stays **blue for ~2 s**  
4. Device wipes Matter state and reboots unpaired

---

## Build & flash

- Use Arduino IDE or `arduino-cli`  
- Select an ESP32 Dev Kit board  
- **Partition Scheme must be set to `Huge APP`** (Matter does not fit otherwise)  
- Set Wi-Fi credentials** in `wifiCredentials.h`
- Then build & upload as usual

---

## Status LED

| State                           | LED behavior         |
|---------------------------------|-----------------------|
| Normal operation                | off  |
| Reset press detected            | short red flash      |
| Decommissioning execution       | solid blue ~2 s       |
| Wi-Fi / Matter stack states     | off         |

---

## Notes

- No BLE commissioning path is compiled or linked
- Use pairing code 3497-011-2332 or [this QR code](https://project-chip.github.io/connectedhomeip/qrcode.html?data=MT:Y.K9042C00KA0648G00)
- Integrates as a Matter OnOffLight endpoints (compound devices with 6 lights)

---
