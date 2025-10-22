# MatterNeon

Matter firmware pro [LaskaKit ESP Neon Shield](https://github.com/LaskaKit/ESP_Neon_Shield/blob/main/README.md) a [LaskaKit ESP32 Dev Kit](https://github.com/LaskaKit/ESP32-DEVKit/blob/main/README.md)  

K dispozici na [LaskaKit](https://laskakit.cz)

Licencováno pod Apache License, Version 2.0  
Autor: Martin Malý — https://github.com/maly

---

## Tech

- Platforma: Arduino / ESP32
- Konektivita: Wi-Fi (bez BLE commissioning)
- Protokol: Matter (přes Wi-Fi)
- Cílový HW: ESP32 Dev Kit + ESP Neon Shield
- Účel: ovládání neonových trubic jako Matter světelné zařízení

---

## Nastavení Wi-Fi

Před překladem je nutné **nastavit Wi-Fi** v `wifiCredentials.h`.  
Sketch **nepoužívá BLE commissioning**, pouze statické Wi-Fi z hlavičkového souboru.

---

## Decommissioning (tovární reset)

ESP32 Dev Kit **nemá tlačítko BOOT**.  
Decommissioning (odpárování) se provádí sekvencí stisků tlačítka RESET:

1. Stiskněte **RESET** 5× za sebou, s rozestupem ~1 s  
2. Po každém stisku krátce blikne LED **červeně**  
3. Po pátém stisku LED svítí **modře ~2 s**  
4. Zařízení smaže Matter stav a restartuje se nespárované

---

## Build & flash

- Použijte Arduino IDE
- Vyberte board ESP32 Dev Kit  
- **Partition Scheme musí být `Huge APP`** (Matter se jinak nevejde)  
- Nastavte Wi-Fi ve `wifiCredentials.h`  
- Poté zbuildujte a nahrajte jako obvykle

---

## LED 

| Stav                            | LED chování          |
|---------------------------------|----------------------|
| Běžný provoz                    | vypnuto     |
| Detekován stisk RESET           | krátký červený záblesk |
| Probíhá decommissioning         | modrá ~2 s           |
| Wi-Fi / Matter stavy            | vypnuto, možno doplnit           |

---

## Poznámky

- Párování přes Bluetooth není použito
- Použijte párovací kód 3497-011-2332 nebo [tento QR kód](https://project-chip.github.io/connectedhomeip/qrcode.html?data=MT:Y.K9042C00KA0648G00)
- Integruje se jako Matter OnOffLight endpointy (compound zařízení se 6 světly)

---
