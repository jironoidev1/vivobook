#include <TFT_eSPI.h> // Hardware-specific library
#include <SPI.h>
#include <lvgl.h>

#include "ui.h"

TFT_eSPI tft = TFT_eSPI();       // Invoke custom library

void setup(void) {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  ui_init();

}


void loop() {
  lv_timer_handler();
  vTaskDelay(5);
}