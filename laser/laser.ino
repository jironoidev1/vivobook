#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Pak24";
const char* password = "xit9^ohe";
const char* mqtt_broker = "broker.emqx.io";       //IP mqtt server
const int   mqtt_port = 1883;         //port mqtt server

const char* topic_light = "topic/light";

WiFiClient espClient;
PubSubClient client(espClient);

//Millis
unsigned long previousMillis = 0;
const long Interval = 5;

//Variable
int laserVL = 0;
int lightVL = 0;

void setup() {
  Serial.begin(115200);

  setup_wifi();
  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  reconnect();

  pinMode(2, OUTPUT);
  pinMode(32, INPUT);
  pinMode(33, OUTPUT);

}

void loop() {
  if (!client.connected()) {
    digitalWrite(2, LOW);
    reconnect();
    
  }

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= Interval){
    previousMillis = currentMillis;
    digitalWrite(2, HIGH);

    laserVL = analogRead(32);
    client.publish("topic/laser", String(laserVL).c_str());

  }

  client.loop();
}
