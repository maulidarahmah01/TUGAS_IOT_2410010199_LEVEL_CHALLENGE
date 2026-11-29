
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char* client_id = "ESP32_2410010199";

const char* topic_suhu = "iot/2410010199/sensor/suhu";
const char* topic_led = "iot/2410010199/aktuator/led";
const char* topic_pwm = "iot/2410010199/aktuator/pwm";
const char* topic_status = "iot/2410010199/status/led";
const char* topic_alarm = "iot/2410010199/alarm/suhu";

#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);

unsigned long previousMillis = 0;
const long interval = 5000;

bool ledEnabled = false;
int brightness = 255;
bool alarmActive = false;

void applyLED() {
  analogWrite(LED_PIN, ledEnabled ? brightness : 0);
}

void setup_wifi() {
  Serial.print("Menghubungkan WiFi");
  WiFi.begin(ssid, password, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi berhasil terhubung!");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  message.trim();
  message.toUpperCase();

  if (String(topic) == topic_led) {
    if (message == "ON") {
      ledEnabled = true;
    } else if (message == "OFF") {
      ledEnabled = false;
    } else {
      return;
    }

    applyLED();
    client.publish(topic_status, ledEnabled ? "ON" : "OFF");
    Serial.println(ledEnabled ? "LED ON" : "LED OFF");
  }

  if (String(topic) == topic_pwm) {
    int value = message.toInt();

    if (value >= 0 && value <= 255) {
      brightness = value;
      applyLED();

      Serial.print("Kecerahan LED: ");
      Serial.println(brightness);
    }
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan MQTT...");

    if (client.connect(client_id)) {
      Serial.println("Berhasil!");

      client.subscribe(topic_led);
      client.subscribe(topic_pwm);

      client.publish(topic_status, ledEnabled ? "ON" : "OFF");
    } else {
      Serial.print("Gagal, kode: ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  applyLED();

  dht.begin();
  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  Serial.println("Sistem IoT Level 2 siap!");
}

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

if (suhu > 35 && !alarmActive) {
  client.publish(topic_alarm, "SUHU TINGGI");
  alarmActive = true;
  Serial.println("ALARM: SUHU DI ATAS 35 C!");

} else if (suhu <= 35 && alarmActive) {
  client.publish(topic_alarm, "SUHU NORMAL");
  alarmActive = false;
  Serial.println("SUHU KEMBALI NORMAL");
}
  }
}
