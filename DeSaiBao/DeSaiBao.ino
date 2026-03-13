int currentButt = LOW;
int lastButt = HIGH;
int CheckButt = LOW;
int lastTime = millis();

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(18, INPUT_PULLDOWN);

}

void loop() {
  // put your main code here, to run repeatedly:
  currentButt = digitalRead(18);

  if (CheckButt != currentButt){
    lastTime = millis();
    CheckButt = currentButt;
  }

  if ((millis() - lastTime) > 50){
    if (lastButt == LOW && currentButt == HIGH) {
      Serial.println("กดอยู่");
    }
    if (lastButt == HIGH && currentButt == LOW) {
      Serial.println("ปล่อยอยู่");
    }
    lastButt = currentButt;
  }

}
