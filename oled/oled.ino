#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define OLED_RESET 4

String username, current_time, distance;

Adafruit_SSD1306 display(OLED_RESET);

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3c); //initialize I2C addr 0x3c

}

void loop() {
  display.clearDisplay();

  display.setTextColor(WHITE, BLACK);
  display.setCursor(0, 0);
  display.setTextSize(2);
  display.println("Welcome..");

  display.setCursor(0, 20);
  display.setTextSize(2);
  display.println(username);

  display.setCursor(0, 40);
  display.setTextSize(1);
  display.print("time : ");
  display.setTextColor(BLACK, WHITE); 
  display.println(current_time);

  display.setCursor(0, 50);
  display.setTextColor(WHITE, BLACK); 
  display.print("Distance: ");
  display.print(distance);
  display.println(" cm");
  display.display();
}