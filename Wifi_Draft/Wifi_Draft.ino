#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Pak24";                   //wifi name
const char* password = "xit9^ohe";           //wifi password
const char* mqtt_broker = "broker.emqx.io";       //IP mqtt server
const int   mqtt_port = 1883;         //port mqtt server

const char* str_TOPIC = "Group5/str";
const char* num_TOPIC = "Group5/num";

WiFiClient espClient;
PubSubClient client(espClient);

//Millis
unsigned long previousMillis = 0;
const long Interval = 333;

//Variable
int num = 0;
int Rnum = 0;

void setup() {
  Serial.begin(115200);

  setup_wifi();
  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  reconnect();

  pinMode(2, OUTPUT);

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

    Rnum += 1;
    client.publish("topic", String(Rnum).c_str());

  }

  client.loop();
}
