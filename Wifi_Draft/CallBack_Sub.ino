//เพิ่ม client.subscribe({topic}); เพื่อ sub

void callback(char *topic, byte *payload, unsigned int length) {

  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  Serial.print("Message: ");
  Serial.println(message);

  if (strcmp(topic, num_TOPIC) == 0) {
    num = message.toInt();
    Serial.println(num);
  }
  
  else if (strcmp(topic, str_TOPIC) == 0) {
    if(message == "on"){
      Serial.println("on");
    }
    else if(message == "off"){
      Serial.println("off");
    }
  }

}

void reconnect() {
  while (!client.connected()) {
    String client_id = "esp32-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());

    if (client.connect(client_id.c_str())) {
      Serial.println("Public MQTT broker connected");
      client.subscribe(str_TOPIC);
      client.subscribe(num_TOPIC);
      delay(1000);

    }

    else {
      Serial.print("Failed with state ");
      Serial.println(client.state());
      delay(1000);
      
    }
  }
}
