#include <Keypad.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

Servo m1;

LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte ROWS = 4; //four rows
const byte COLS = 4; //three columns
char keys[ROWS][COLS] = {
  {'1', '2', '3', NO_KEY},
  {'4', '5', '6', NO_KEY},
  {'7', '8', '9', 'C'},
  {NO_KEY, '0', NO_KEY, 'D'}
};

String keyword = "";

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );
void setup() {
  Serial.begin(9600);
  Serial.println("Please Enter Key : ");
  m1.attach(11);
  m1.write(90);

  lcd.init();  
  lcd.backlight();
  lcd.setCursor(0, 0);

}
void loop() {
  char key = keypad.getKey();
  if (key != NO_KEY) {
    lcd.clear();
    if (key == 'C'){
      keyword.remove(keyword.length() - 1);
      lcd.print(keyword);
    }else if (key == 'D'){
      m1.write(keyword.toInt());
      keyword = "";
      lcd.print(keyword);
      
    }else{
      keyword += key;
      lcd.print(keyword);
    }
  }
}