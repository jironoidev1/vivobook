//เพิ่ม client.subscribe({topic}); เพื่อ sub

void callback(char *topic, byte *payload, unsigned int length) {

  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  if (strcmp(topic, topic_light) == 0) {
    lightVL = message.toInt();
    analogWrite(33, lightVL);
  }

  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  Serial.print("Message: ");
  Serial.println(message);

}

void reconnect() {
  while (!client.connected()) {
    String client_id = "esp32-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());

    if (client.connect(client_id.c_str())) {
      Serial.println("Public MQTT broker connected");
      delay(1000);
      client.subscribe(topic_light);

    }

    else {
      Serial.print("Failed with state ");
      Serial.println(client.state());
      delay(1000);
      
    }
  }
}
