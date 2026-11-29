
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ESP32Servo.h>

// WIFI DAN MQTT
const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char* client_id = "ESP32_2410010199_Level3";

// TOPIK MQTT LEVEL 1-3
const char* topic_suhu = "iot/2410010199/sensor/suhu";
const char* topic_led = "iot/2410010199/aktuator/led";
const char* topic_pwm = "iot/2410010199/aktuator/pwm";
const char* topic_status_led = "iot/2410010199/status/led";
const char* topic_alarm = "iot/2410010199/alarm/suhu";

const char* topic_mode = "iot/2410010199/aktuator/mode";
const char* topic_buzzer = "iot/2410010199/aktuator/buzzer";
const char* topic_servo = "iot/2410010199/aktuator/servo";

const char* topic_status_mode = "iot/2410010199/status/mode";
const char* topic_status_buzzer = "iot/2410010199/status/buzzer";
const char* topic_status_servo = "iot/2410010199/status/servo";

// PIN ESP32
#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2
#define BUZZER_PIN 4
#define SERVO_PIN 13

DHT dht(DHTPIN, DHTTYPE);
Servo myServo;

WiFiClient espClient;
PubSubClient client(espClient);

// VARIABEL SISTEM
unsigned long previousMillis = 0;
const long interval = 5000;

bool ledEnabled = false;
int brightness = 255;

bool alarmActive = false;
bool buzzerEnabled = false;

bool autoMode = true;
int servoAngle = 0;
float lastTemperature = 0;

// MENGATUR LED
void applyLED() {
  analogWrite(LED_PIN, ledEnabled ? brightness : 0);
}

// MENGATUR BUZZER
void setBuzzer(bool state) {
  buzzerEnabled = state;

  if (buzzerEnabled) {
    tone(BUZZER_PIN, 2000);
  } else {
    noTone(BUZZER_PIN);
  }

  client.publish(topic_status_buzzer,
                  buzzerEnabled ? "ON" : "OFF");
}

// MENGATUR SERVO
void setServo(int angle) {
  servoAngle = constrain(angle, 0, 180);
  myServo.write(servoAngle);

  char value[5];
  snprintf(value, sizeof(value), "%d", servoAngle);
  client.publish(topic_status_servo, value);
}

// MODE OTOMATIS
void runAutomaticMode() {
  if (lastTemperature > 35) {
    setBuzzer(true);
    setServo(90);
  } else {
    setBuzzer(false);
    setServo(0);
  }
}

// WIFI
void setup_wifi() {
  Serial.print("Menghubungkan WiFi");

  WiFi.begin(ssid, password, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi berhasil terhubung!");
}

// MENERIMA PERINTAH MQTT
void callback(char* topic, byte* payload,
               unsigned int length) {

  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  message.trim();
  String receivedTopic = String(topic);

  Serial.print("Perintah diterima: ");
  Serial.print(receivedTopic);
  Serial.print(" = ");
  Serial.println(message);

  // MODE AUTO / MANUAL
  if (receivedTopic == topic_mode) {
    message.toUpperCase();

    if (message == "AUTO") {
      autoMode = true;
      client.publish(topic_status_mode, "AUTO");
      runAutomaticMode();
    } 
    else if (message == "MANUAL") {
      autoMode = false;
      client.publish(topic_status_mode, "MANUAL");
    }
  }

  // KONTROL LED
  else if (receivedTopic == topic_led) {
    message.toUpperCase();

    if (message == "ON") ledEnabled = true;
    else if (message == "OFF") ledEnabled = false;
    else return;

    applyLED();

    client.publish(topic_status_led,
                   ledEnabled ? "ON" : "OFF");
  }

  // KONTROL PWM LED
  else if (receivedTopic == topic_pwm) {
    int value = message.toInt();

    if (value >= 0 && value <= 255) {
      brightness = value;
      applyLED();

      Serial.print("Kecerahan LED: ");
      Serial.println(brightness);
    }
  }

  // KONTROL BUZZER MANUAL
  else if (receivedTopic == topic_buzzer) {
    if (!autoMode) {
      message.toUpperCase();

      if (message == "ON") setBuzzer(true);
      else if (message == "OFF") setBuzzer(false);
    }
  }

  // KONTROL SERVO MANUAL
  else if (receivedTopic == topic_servo) {
    if (!autoMode) {
      int angle = message.toInt();

      if (angle >= 0 && angle <= 180) {
        setServo(angle);
      }
    }
  }
}

// KONEKSI MQTT
void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan MQTT...");

    if (client.connect(client_id)) {
      Serial.println("Berhasil!");

      client.subscribe(topic_led);
      client.subscribe(topic_pwm);
      client.subscribe(topic_mode);
      client.subscribe(topic_buzzer);
      client.subscribe(topic_servo);

      client.publish(topic_status_led,
                     ledEnabled ? "ON" : "OFF");

      client.publish(topic_status_mode,
                     autoMode ? "AUTO" : "MANUAL");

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
  dht.begin();

  myServo.setPeriodHertz(50);
  myServo.attach(SERVO_PIN, 500, 2400);
  myServo.write(0);

  applyLED();
  noTone(BUZZER_PIN);

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  Serial.println("Sistem IoT Level 3 siap!");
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

    lastTemperature = suhu;

    char temperature[10];
    dtostrf(suhu, 1, 1, temperature);

    client.publish(topic_suhu, temperature);

    Serial.print("Suhu: ");
    Serial.print(temperature);
    Serial.println(" C");

    // ALARM SUHU LEVEL 2
    if (suhu > 35 && !alarmActive) {
      client.publish(topic_alarm, "SUHU TINGGI");
      alarmActive = true;
      Serial.println("ALARM: SUHU TINGGI!");
    } 
    else if (suhu <= 35 && alarmActive) {
      client.publish(topic_alarm, "SUHU NORMAL");
      alarmActive = false;
      Serial.println("SUHU KEMBALI NORMAL");
    }

    // KONTROL OTOMATIS LEVEL 3
    if (autoMode) {
      runAutomaticMode();
    }
  }
}
