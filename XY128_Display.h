#ifndef XY128_DISPLAY_H
#define XY128_DISPLAY_H

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>

class XY128_Display : public Adafruit_GFX {
  private:
    uint8_t _cs, _dc, _rst, _sck, _mosi;
    SPISettings spiSettings;

    void writeComm(uint8_t cmd) {
      SPI.beginTransaction(spiSettings);
      digitalWrite(_dc, LOW);
      digitalWrite(_cs, LOW);
      SPI.transfer(cmd);
      digitalWrite(_cs, HIGH);
      SPI.endTransaction();
    }

    void writeData(uint8_t data) {
      SPI.beginTransaction(spiSettings);
      digitalWrite(_dc, HIGH);
      digitalWrite(_cs, LOW);
      SPI.transfer(data);
      digitalWrite(_cs, HIGH);
      SPI.endTransaction();
    }

    void setAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
      writeComm(0x2A);
      writeData(x0 >> 8); writeData(x0 & 0xFF);
      writeData(x1 >> 8); writeData(x1 & 0xFF);

      writeComm(0x2B);
      writeData(y0 >> 8); writeData(y0 & 0xFF);
      writeData(y1 >> 8); writeData(y1 & 0xFF);

      writeComm(0x2C);
    }

  public:
    XY128_Display(uint8_t cs, uint8_t dc, uint8_t rst, uint8_t sck = 18, uint8_t mosi = 23)
      : Adafruit_GFX(240, 240), _cs(cs), _dc(dc), _rst(rst), _sck(sck), _mosi(mosi), spiSettings(27000000, MSBFIRST, SPI_MODE0) {}

    void begin() {
      pinMode(_dc, OUTPUT);
      pinMode(_cs, OUTPUT);
      pinMode(_rst, OUTPUT);
      digitalWrite(_cs, HIGH);

      SPI.begin(_sck, -1, _mosi, _cs);

      // Hardware Reset
      digitalWrite(_rst, HIGH);
      delay(50);
      digitalWrite(_rst, LOW);
      delay(100);
      digitalWrite(_rst, HIGH);
      delay(150);

      // Factory Initialization Sequence for XY1.28YTFT-S7P (ST77912)
      writeComm(0xF0); writeData(0x01);
      writeComm(0xF1); writeData(0x01);
      writeComm(0x7A); writeData(0x83);
      writeComm(0xB0); writeData(0x5E);
      writeComm(0xB1); writeData(0x55);
      writeComm(0xB2); writeData(0x24);
      writeComm(0xB4); writeData(0xA7);
      writeComm(0xB5); writeData(0x54);
      writeComm(0xB6); writeData(0x8B);
      writeComm(0xB7); writeData(0x50);
      writeComm(0xBA); writeData(0x00);
      writeComm(0xBB); writeData(0x08);
      writeComm(0xBC); writeData(0x08);
      writeComm(0xBD); writeData(0x00);
      writeComm(0xC0); writeData(0x80);
      writeComm(0xC1); writeData(0x08);
      writeComm(0xC2); writeData(0x54);
      writeComm(0xC3); writeData(0x80);
      writeComm(0xC4); writeData(0x08);
      writeComm(0xC5); writeData(0x54);
      writeComm(0xC6); writeData(0xA9);
      writeComm(0xC7); writeData(0x41);
      writeComm(0xC8); writeData(0x51);
      writeComm(0xC9); writeData(0xA9);
      writeComm(0xCA); writeData(0x41);
      writeComm(0xCB); writeData(0x51);
      writeComm(0xD0); writeData(0x80);
      writeComm(0xD1); writeData(0xF0);
      writeComm(0xD2); writeData(0xF0);
      writeComm(0xF5); writeData(0x00); writeData(0xA5);
      writeComm(0xDD); writeData(0x36);
      writeComm(0xDE); writeData(0x36);
      writeComm(0xF0); writeData(0x02);
      writeComm(0xF1); writeData(0x01);

      writeComm(0xE0);
      writeData(0xF0); writeData(0x16); writeData(0x1C); writeData(0x0A);
      writeData(0x0A); writeData(0x06); writeData(0x3E); writeData(0x33);
      writeData(0x53); writeData(0x07); writeData(0x14); writeData(0x13);
      writeData(0x31); writeData(0x35);

      writeComm(0xE1);
      writeData(0xF0); writeData(0x16); writeData(0x1C); writeData(0x0A);
      writeData(0x0A); writeData(0x06); writeData(0x3E); writeData(0x33);
      writeData(0x53); writeData(0x07); writeData(0x14); writeData(0x13);
      writeData(0x31); writeData(0x35);

      writeComm(0xF0); writeData(0x10);
      writeComm(0xF3); writeData(0x10);
      writeComm(0xE0); writeData(0x0B);
      writeComm(0xE1); writeData(0x00);
      writeComm(0xE2); writeData(0x00);
      writeComm(0xE3); writeData(0x00);
      writeComm(0xE4); writeData(0xE0);
      writeComm(0xE5); writeData(0x06);
      writeComm(0xE6); writeData(0x21);
      writeComm(0xE7); writeData(0x80);
      writeComm(0xE8); writeData(0x0A);
      writeComm(0xE9); writeData(0x00);
      writeComm(0xEA); writeData(0x04);
      writeComm(0xEB); writeData(0x00);
      writeComm(0xEC); writeData(0x00);
      writeComm(0xED); writeData(0x24);
      writeComm(0xEE); writeData(0x00);
      writeComm(0xEF); writeData(0x00);
      writeComm(0xF8); writeData(0xFF);
      writeComm(0xF9); writeData(0x00);
      writeComm(0xFA); writeData(0x00);
      writeComm(0xFB); writeData(0x30);
      writeComm(0xFC); writeData(0x00);
      writeComm(0xFD); writeData(0x00);
      writeComm(0xFE); writeData(0x00);
      writeComm(0xFF); writeData(0x00);
      writeComm(0x60); writeData(0x40);
      writeComm(0x61); writeData(0x08);
      writeComm(0x62); writeData(0x00);
      writeComm(0x63); writeData(0x41);
      writeComm(0x64); writeData(0xED);
      writeComm(0x65); writeData(0x00);
      writeComm(0x66); writeData(0x40);
      writeComm(0x67); writeData(0x00);
      writeComm(0x68); writeData(0x00);
      writeComm(0x69); writeData(0x40);
      writeComm(0x6A); writeData(0x00);
      writeComm(0x6B); writeData(0x00);
      writeComm(0x70); writeData(0x40);
      writeComm(0x71); writeData(0x07);
      writeComm(0x72); writeData(0x00);
      writeComm(0x73); writeData(0x41);
      writeComm(0x74); writeData(0xEC);
      writeComm(0x75); writeData(0x00);
      writeComm(0x76); writeData(0x40);
      writeComm(0x77); writeData(0x00);
      writeComm(0x78); writeData(0x00);
      writeComm(0x79); writeData(0x40);
      writeComm(0x7A); writeData(0x00);
      writeComm(0x7B); writeData(0x00);
      writeComm(0x80); writeData(0x48);
      writeComm(0x81); writeData(0x00);
      writeComm(0x82); writeData(0x0A);
      writeComm(0x83); writeData(0x01);
      writeComm(0x84); writeData(0xEA);
      writeComm(0x85); writeData(0x00);
      writeComm(0x86); writeData(0x00);
      writeComm(0x87); writeData(0x00);
      writeComm(0x88); writeData(0x48);
      writeComm(0x89); writeData(0x00);
      writeComm(0x8A); writeData(0x0C);
      writeComm(0x8B); writeData(0x01);
      writeComm(0x8C); writeData(0xEC);
      writeComm(0x8D); writeData(0x00);
      writeComm(0x8E); writeData(0x00);
      writeComm(0x8F); writeData(0x00);
      writeComm(0x90); writeData(0x48);
      writeComm(0x91); writeData(0x00);
      writeComm(0x92); writeData(0x0E);
      writeComm(0x93); writeData(0x01);
      writeComm(0x94); writeData(0xEE);
      writeComm(0x95); writeData(0x00);
      writeComm(0x96); writeData(0x00);
      writeComm(0x97); writeData(0x00);
      writeComm(0x98); writeData(0x48);
      writeComm(0x99); writeData(0x00);
      writeComm(0x9A); writeData(0x10);
      writeComm(0x9B); writeData(0x01);
      writeComm(0x9C); writeData(0xF0);
      writeComm(0x9D); writeData(0x00);
      writeComm(0x9E); writeData(0x00);
      writeComm(0x9F); writeData(0x00);
      writeComm(0xA0); writeData(0x48);
      writeComm(0xA1); writeData(0x00);
      writeComm(0xA2); writeData(0x09);
      writeComm(0xA3); writeData(0x01);
      writeComm(0xA4); writeData(0xE9);
      writeComm(0xA5); writeData(0x00);
      writeComm(0xA6); writeData(0x00);
      writeComm(0xA7); writeData(0x00);
      writeComm(0xA8); writeData(0x48);
      writeComm(0xA9); writeData(0x00);
      writeComm(0xAA); writeData(0x0B);
      writeComm(0xAB); writeData(0x01);
      writeComm(0xAC); writeData(0xEB);
      writeComm(0xAD); writeData(0x00);
      writeComm(0xAE); writeData(0x00);
      writeComm(0xAF); writeData(0x00);
      writeComm(0xB0); writeData(0x48);
      writeComm(0xB1); writeData(0x00);
      writeComm(0xB2); writeData(0x0D);
      writeComm(0xB3); writeData(0x01);
      writeComm(0xB4); writeData(0xED);
      writeComm(0xB5); writeData(0x00);
      writeComm(0xB6); writeData(0x00);
      writeComm(0xB7); writeData(0x00);
      writeComm(0xB8); writeData(0x48);
      writeComm(0xB9); writeData(0x00);
      writeComm(0xBA); writeData(0x0F);
      writeComm(0xBB); writeData(0x01);
      writeComm(0xBC); writeData(0xEF);
      writeComm(0xBD); writeData(0x00);
      writeComm(0xBE); writeData(0x00);
      writeComm(0xBF); writeData(0x00);
      writeComm(0xC0); writeData(0x88);
      writeComm(0xC1); writeData(0x99);
      writeComm(0xC2); writeData(0x01);
      writeComm(0xC3); writeData(0xAA);
      writeComm(0xC4); writeData(0xBB);
      writeComm(0xC5); writeData(0x74);
      writeComm(0xC6); writeData(0x65);
      writeComm(0xC7); writeData(0x56);
      writeComm(0xC8); writeData(0x47);
      writeComm(0xC9); writeData(0x10);
      writeComm(0xD0); writeData(0x88);
      writeComm(0xD1); writeData(0x99);
      writeComm(0xD2); writeData(0x01);
      writeComm(0xD3); writeData(0xAA);
      writeComm(0xD4); writeData(0xBB);
      writeComm(0xD5); writeData(0x74);
      writeComm(0xD6); writeData(0x65);
      writeComm(0xD7); writeData(0x56);
      writeComm(0xD8); writeData(0x47);
      writeComm(0xD9); writeData(0x10);

      writeComm(0xF0); writeData(0x08);
      writeComm(0xF2); writeData(0x08);
      writeComm(0x71); writeData(0x03);
      writeComm(0x73); writeData(0x30);
      writeComm(0x76); writeData(0x00);
      writeComm(0x78); writeData(0x33);
      writeComm(0x79); writeData(0x01);
      writeComm(0x7B); writeData(0xFA);
      writeComm(0x7E); writeData(0x16);
      writeComm(0x86); writeData(0x55);
      writeComm(0x89); writeData(0x61);
      writeComm(0x8A); writeData(0x00);
      writeComm(0xF0); writeData(0x01);
      writeComm(0xF1); writeData(0x01);
      writeComm(0xA0); writeData(0x0B);

      for (uint8_t i = 0x2A; i <= 0x33; i++) {
        writeComm(0xA3); writeData(i);
        writeComm(0xA5); writeData(0xC3);
        delay(1);
      }

      writeComm(0x3A); writeData(0x05);
      writeComm(0xA0); writeData(0x09);
      writeComm(0xF0); writeData(0x00);
      writeComm(0xF1); writeData(0x10);
      writeComm(0xF2); writeData(0x84);
      writeComm(0xF3); writeData(0x01);
      writeComm(0x21);
      writeComm(0x11);
      delay(120);
      writeComm(0x29);
      delay(20);
    }

    void drawPixel(int16_t x, int16_t y, uint16_t color) override {
      if ((x < 0) || (x >= _width) || (y < 0) || (y >= _height)) return;
      setAddressWindow(x, y, x, y);
      digitalWrite(_dc, HIGH);
      digitalWrite(_cs, LOW);
      SPI.beginTransaction(spiSettings);
      SPI.transfer16(color);
      digitalWrite(_cs, HIGH);
      SPI.endTransaction();
    }

    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override {
      if ((x >= _width) || (y >= _height)) return;
      if ((x + w - 1) >= _width)  w = _width  - x;
      if ((y + h - 1) >= _height) h = _height - y;
      
      setAddressWindow(x, y, x + w - 1, y + h - 1);
      digitalWrite(_dc, HIGH);
      digitalWrite(_cs, LOW);
      SPI.beginTransaction(spiSettings);
      
      uint32_t totalPixels = (uint32_t)w * h;
      for (uint32_t i = 0; i < totalPixels; i++) {
        SPI.transfer16(color);
      }
      
      digitalWrite(_cs, HIGH);
      SPI.endTransaction();
    }

    void fillScreen(uint16_t color) override {
      fillRect(0, 0, _width, _height, color);
    }
};

#endif
