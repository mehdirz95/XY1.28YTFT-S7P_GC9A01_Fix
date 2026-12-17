# 🔧 XY1.28YTFT-S7P (GC9A01 Black Screen Fix)

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Adafruit GFX Compatible](https://img.shields.io/badge/Adafruit__GFX-Compatible-brightgreen.svg)]()
[![Developed by](https://img.shields.io/badge/Maintained%20by-@BOZZORG.RAH-purple.svg)](https://instagram.com/BOZZORG.RAH)

A verified, working **Adafruit_GFX** driver fix for 1.28-inch circular 240x240 TFT LCD displays that fail to work with standard GC9A01 libraries.

---

## ⚠️ Important Compatibility Note (Check your module's back!)

Before using this library, check the PCB printing on the back of your round display:

- **If your module is marked `XY1.28YTFT-S7P` and gives a BLACK SCREEN with standard libraries:** 
  👉 **You need THIS repository.** Your module contains the newer **Sitronix ST77912** IC with custom Gate-In-Panel (GIP) timing.
- **If your module is marked `VER 1.0` (or works with default Adafruit_GC9A01):** 
  👉 Your module has a genuine GC9A01 chip and will work fine with standard libraries.

---

## 📌 Pinout & Wiring (ESP32 Hardware SPI)

| Module Pin | Function | ESP32 GPIO | Note |
| :--- | :--- | :--- | :--- |
| **GND** | Ground | GND | Power Ground |
| **VCC** | Power | 3.3V | Connect to 3.3V |
| **SCL / SCK** | SPI Clock | GPIO 18 | VSPI SCK |
| **SDA / MOSI** | SPI Data | GPIO 23 | VSPI MOSI |
| **RES / RST** | Reset | GPIO 4 | Hardware Reset |
| **DC** | Data / Command | GPIO 15 | Register Select |
| **CS / BLK** | Chip Select / LED | GPIO 5 | If labeled **BLK**, connect to 3.3V |

---

## 🚀 How to Use

1. Install **Adafruit GFX Library** in your Arduino IDE (`Sketch -> Include Library -> Manage Libraries`).
2. Download or clone this repository.
3. Include `XY128_Display.h` in your sketch.
4. Enjoy all standard `Adafruit_GFX` drawing functions (`print`, `drawCircle`, `fillRect`, etc.)!

---

## 👨‍💻 Author & Credits

- **Fix & Discovery by:** Mehdi ([@BOZZORG.RAH](https://instagram.com/BOZZORG.RAH))
- **Instagram:** [@BOZZORG.RAH](https://instagram.com/BOZZORG.RAH)
- Special thanks to the open-source community.

If this fix solved your black screen problem, consider starring ⭐ this repository!
