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

  if (strcmp(topic, Servo_TOPIC) == 0) {
    if(message == "on"){
      Swing = true;
    }
    else if(message == "off"){
      Swing = false;
    }
  }else if (strcmp(topic, light_TOPIC) == 0) {
    if(message == "on"){
      lightbtn = true;
      digitalWrite(12, HIGH);
    }
    else if(message == "off"){
      lightbtn = false;
      digitalWrite(12, LOW);
    }
  }else if (strcmp(topic, speed_TOPIC) == 0) {
    speed = message.toInt();
    Serial.println(speed);
  }

}

void reconnect() {
  while (!client.connected()) {
    String client_id = "esp32-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());

    if (client.connect(client_id.c_str())) {
      Serial.println("Public MQTT broker connected");
      client.subscribe(Servo_TOPIC);
      client.subscribe(light_TOPIC);
      client.subscribe(speed_TOPIC);

      delay(1000);
    } else {
      Serial.print("Failed with state ");
      Serial.println(client.state());
      delay(1000);
    }
  }
}
