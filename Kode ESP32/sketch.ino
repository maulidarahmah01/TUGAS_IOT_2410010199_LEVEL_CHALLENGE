
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// WIFI WOKWI
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT EMQX
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

const char* client_id = "ESP32_2410010199";

// TOPIK MQTT
const char* topic_suhu = "iot/2410010199/sensor/suhu";
const char* topic_led = "iot/2410010199/aktuator/led";
const char* topic_status = "iot/2410010199/status/led";

// PIN ESP32
#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2

DHT dht(DHTPIN, DHTTYPE);

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long previousMillis = 0;
const long interval = 5000;

bool ledState = false;

// KONEKSI WIFI
void setup_wifi() {
  Serial.print("Menghubungkan WiFi");

  WiFi.begin(ssid, password, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi berhasil terhubung!");
}

// MENERIMA PERINTAH LED
void callback(char* topic, byte* payload,
              unsigned int length) {

  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  message.trim();
  message.toUpperCase();

  if (String(topic) == topic_led) {

    if (message == "ON") {
      ledState = true;
      digitalWrite(LED_PIN, HIGH);
    }
    else if (message == "OFF") {
      ledState = false;
      digitalWrite(LED_PIN, LOW);
    }
    else {
      return;
    }

    client.publish(topic_status,
                   ledState ? "ON" : "OFF");

    Serial.println(ledState ? "LED ON" : "LED OFF");
  }
}

// KONEKSI MQTT
void reconnect() {

  while (!client.connected()) {

    Serial.print("Menghubungkan MQTT...");

    if (client.connect(client_id)) {

      Serial.println("Berhasil!");

      client.subscribe(topic_led);

      client.publish(topic_status,
                     ledState ? "ON" : "OFF");

    } else {

      Serial.print("Gagal, kode: ");
      Serial.println(client.state());

      delay(2000);
    }
  }
}

// SETUP
void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  Serial.println("Sistem IoT siap!");
}

// LOOP
void loop() {

  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    float suhu = dht.readTemperature();

    if (isnan(suhu)) {
      Serial.println("Gagal membaca DHT22!");
      return;
    }

    char temperature[10];
    dtostrf(suhu, 1, 1, temperature);

    client.publish(topic_suhu, temperature);

    Serial.print("Suhu: ");
    Serial.print(temperature);
    Serial.println(" C");
  }
}
