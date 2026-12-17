#include <XY128_Display.h>

// ESP32 Pin definitions
#define TFT_CS    5
#define TFT_DC   15
#define TFT_RST   4
#define TFT_SCK  18
#define TFT_MOSI 23

// Colors
#define COLOR_BLACK   0x0000
#define COLOR_BLUE    0x001F
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_CYAN    0x07FF
#define COLOR_WHITE   0xFFFF

XY128_Display tft(TFT_CS, TFT_DC, TFT_RST, TFT_SCK, TFT_MOSI);

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.fillScreen(COLOR_BLACK);

  // Draw UI Borders
  tft.drawCircle(120, 120, 118, COLOR_CYAN);
  tft.drawCircle(120, 120, 115, COLOR_BLUE);

  // Text
  tft.setTextColor(COLOR_WHITE);
  tft.setTextSize(2);
  tft.setCursor(65, 80);
  tft.println("XY1.28Y");

  tft.setTextColor(COLOR_GREEN);
  tft.setTextSize(2);
  tft.setCursor(55, 110);
  tft.println("WORKING!");
}

int counter = 0;

void loop() {
  tft.fillRect(90, 150, 60, 25, COLOR_BLACK);
  tft.setTextColor(COLOR_CYAN);
  tft.setTextSize(2);
  tft.setCursor(105, 155);
  tft.print(counter++);
  delay(500);
}
