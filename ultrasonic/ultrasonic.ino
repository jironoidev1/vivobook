#define TRIG_PIN 23
#define ECHO_PIN 22
float duration_us, distance_cm;

void setup() {

  Serial.begin (115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(14, OUTPUT);

}

void loop() {
  // send and stop while 10ms
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // measure duration of pulse from ECHO pin
  duration_us = pulseIn(ECHO_PIN, HIGH);
  distance_cm = 0.017 * duration_us;

  if (distance_cm <=10) {
    analogWrite(13, 200);
    analogWrite(12, 150);
    analogWrite(14, 1);

  }else if (distance_cm <= 20) {
    analogWrite(13, 50);
    analogWrite(12, 0);
    analogWrite(14, 156);
  }else if (distance_cm > 20) {
    analogWrite(13, 0);
    analogWrite(12, 200);
    analogWrite(14, 100);
  }

  // print the value to Serial Monitor
  Serial.print("distance: ");
  Serial.print(distance_cm);
  Serial.println(" cm");
  delay(333);
}