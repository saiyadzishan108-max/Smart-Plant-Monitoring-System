#include <WiFi.h>
#include <DHTesp.h>

#define LED_PIN 2
#define DHT_PIN 15

const char* ssid = "Wokwi-GUEST";
const char* password = "";

DHTesp dht;

bool ledState = false;

unsigned long previousMillis = 0;
const unsigned long interval = 2000;

void showStatus() {
  TempAndHumidity data = dht.getTempAndHumidity();

  Serial.println();
  Serial.println("==============================");
  Serial.println("      ESP32 IoT DASHBOARD");
  Serial.println("==============================");

  Serial.print("WiFi Status: ");
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("CONNECTED");
  } else {
    Serial.println("DISCONNECTED");
  }

  Serial.print("LED Status: ");
  Serial.println(ledState ? "ON" : "OFF");

  if (isnan(data.temperature) || isnan(data.humidity)) {
    Serial.println("DHT22 Sensor Read Failed");
  } else {
    Serial.print("Temperature: ");
    Serial.print(data.temperature, 1);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(data.humidity, 1);
    Serial.println(" %");
  }

  Serial.println("==============================");
  Serial.println("Commands: ON | OFF | STATUS");
  Serial.println();
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.setup(DHT_PIN, DHTesp::DHT22);

  Serial.println("ESP32 IoT Project Starting...");

  WiFi.begin(ssid, password, 6);

Serial.print("Connecting to WiFi");

unsigned long wifiStart = millis();

while (WiFi.status() != WL_CONNECTED &&
       millis() - wifiStart < 10000) {
  delay(500);
  Serial.print(".");
}

Serial.println();

if (WiFi.status() == WL_CONNECTED) {
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
} else {
  Serial.println("WiFi Connection Failed!");
  Serial.println("Running in Offline Simulation Mode");
}

  delay(2000);
  showStatus();
}

void loop() {

  // Read commands from Serial Monitor
  if (Serial.available() > 0) {

    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toUpperCase();

    if (command == "ON") {

      ledState = true;
      digitalWrite(LED_PIN, HIGH);

      Serial.println("LED TURNED ON");
      showStatus();

    } else if (command == "OFF") {

      ledState = false;
      digitalWrite(LED_PIN, LOW);

      Serial.println("LED TURNED OFF");
      showStatus();

    } else if (command == "STATUS") {

      showStatus();

    } else if (command.length() > 0) {

      Serial.println("Invalid Command!");
      Serial.println("Use: ON, OFF, STATUS");
    }
  }

  // Automatically display sensor data every 2 seconds
  if (millis() - previousMillis >= interval) {

    previousMillis = millis();
    showStatus();
  }
}
