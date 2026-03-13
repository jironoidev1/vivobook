void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  pinMode(2, OUTPUT);
  pinMode(16, OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
  if (Serial.available()) {
    String text = Serial.readStringUntil('\n');
    if (text == "a") {
      digitalWrite(2, LOW);
      digitalWrite(16, LOW);
    }
    if (text == "d") {
      digitalWrite(2, HIGH);
      digitalWrite(16, HIGH);
    }
  }

}
