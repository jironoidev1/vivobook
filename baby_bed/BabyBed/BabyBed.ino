#include <WiFi.h>
#include <PubSubClient.h>
#include <SPI.h>
#include <Wire.h>
#include "DHT.h"
#include <ESP32Servo.h>


const char* ssid = "CEnextgen#3";                   //wifi name
const char* password = "CEnextgen#3";           //wifi password
const char* mqtt_broker = "broker.emqx.io";       //IP mqtt server
const int   mqtt_port = 1883;         //port mqtt server

const char* PIR_TOPIC = "Group5/pir";
const char* Servo_TOPIC = "Group5/servo";
const char* Gas_TOPIC = "Group5/gas";
const char* humidity_TOPIC = "Group5/hum";
const char* temp_TOPIC = "Group5/temp";
const char* light_TOPIC = "Group5/light";
const char* speed_TOPIC = "Group5/speed";

WiFiClient espClient;
PubSubClient client(espClient);

#define DHTPIN 23
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

//Millis
unsigned long previousMillis = 0;
const long Interval = 100;

//Variable
bool Swing = false;
int speed = 1 ;

bool lightbtn = false;

Servo myservo;

void setup() {
  Serial.begin(115200);

  setup_wifi();
  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  reconnect();

  pinMode(35, INPUT);
  pinMode(32, INPUT);
  pinMode(34, INPUT);
  pinMode(12, OUTPUT);

  dht.begin();

  myservo.attach(33);

}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= Interval){
    previousMillis = currentMillis;

    int ldrValue = analogRead(34);
    float lux = 500000.0 / (ldrValue + 1);

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    int pir = digitalRead(35);
    int mol = analogRead(32);

    client.publish(PIR_TOPIC, String(pir).c_str());
    client.publish(Gas_TOPIC, String(mol).c_str());
    client.publish(humidity_TOPIC, String(h).c_str());
    client.publish(temp_TOPIC, String(t).c_str());

    if (lightbtn == false){
      if (lux <= 600) {
        digitalWrite(12, HIGH);
      }
      else {
        digitalWrite(12, LOW);
      }
    }


  }


  if(Swing == true){

    for (int pos = 60; pos <= 120; pos += speed) {
      client.loop();
      if(Swing == false){
        break;
      }
      myservo.write(pos);
      delay(1);
    }

    for (int pos = 120; pos >= 60; pos -= speed) {
      client.loop();
      if(Swing == false){
        break;
      }
      myservo.write(pos);
      delay(1);
    }
  }


  client.loop();
}
