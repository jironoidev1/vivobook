#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

#include "hanna.h"

Adafruit_ILI9341 tft = Adafruit_ILI9341(
  TFT_CS, TFT_DC, TFT_RST
);

void setup() {
  tft.begin();
  tft.setRotation(1);

  tft.drawRGBBitmap(0, 0, hanna, 240, 320);
}

void loop() {
}
