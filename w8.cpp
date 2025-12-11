
const char *ssid = "sondhg_shared";
const char *password = "12345678";
const char *mqtt_server = "broker.hivemq.com";
const char *mqtt_topic = "ee4266/group06/temperature";

WiFiClient espClient;
PubSubClient client(espClient);

long lastMsg = 0;

void callback(char *topic, byte *payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("]: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  client.setServer(mqtt_server, 1883);

  client.setCallback(callback);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println("connected");

      // Subscribe vào chính topic mình gửi để tạo vòng lặp
      client.subscribe(mqtt_topic);
      Serial.println("Subscribed to Loopback Topic");

    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  long now = millis();
  // Chu kỳ 5 giây
  if (now - lastMsg > 5000) {
    lastMsg = now;

    float temp = 20.0 + (random(150) / 10.0);
    int hum = random(40, 90);

    static int count = 0;
    count++;

    // JSON Payload
    String payload = "{\"id\": " + String(count) +
                     ", \"temp\": " + String(temp, 1) +
                     ", \"hum\": " + String(hum) + "}";

    client.publish(mqtt_topic, payload.c_str());

    Serial.print("Published message: ");
    Serial.println(payload);
  }
}
