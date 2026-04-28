#include <ESP8266WiFi.h> 
#include <ESP8266HTTPClient.h>
#include <DHT.h>

// WiFi credentials
const char* ssid = "ALHN-FC75";
const char* password = "RzFfNHAs3Z";

// DHT sensor config
#define DHTPIN D4          // Connect DHT data pin to D4
#define DHTTYPE DHT11      // or DHT22 if you use that sensor
DHT dht(DHTPIN, DHTTYPE);

// Pin definitions
#define sensor A0
#define waterPump D3
#define buzzer D7
#define led D6

int moistureThreshold = 850;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Initialize pins
  pinMode(waterPump, OUTPUT);
  digitalWrite(waterPump, HIGH); // HIGH means pump OFF

  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW); // Buzzer OFF

  pinMode(led, OUTPUT);
  digitalWrite(led, LOW); // LED OFF

  // Initialize DHT sensor
  dht.begin();
  delay(2000);
}

void loop() {
  int val = analogRead(sensor);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Moisture Value: ");
  Serial.println(val);
  Serial.print("Temperature: ");
  Serial.println(temperature);
  Serial.print("Humidity: ");
  Serial.println(humidity);

  if (val > moistureThreshold) {
    Serial.println("Soil is DRY → Pump ON, Buzzer ON, LED OFF");
    digitalWrite(waterPump, LOW);  // ON (relay active LOW)
    digitalWrite(buzzer, HIGH);    // ON
    digitalWrite(led, LOW);        // OFF
  } else {
    Serial.println("Soil is WET → Pump OFF, Buzzer OFF, LED ON");
    digitalWrite(waterPump, HIGH); // OFF
    digitalWrite(buzzer, LOW);     // OFF
    digitalWrite(led, HIGH);       // ON
  }

  // Send data to server
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClient client;

    String serverPath = "http://192.168.1.68:5000/send?moisture=" + 
                        String(val) + "&temperature=" + 
                        String(temperature, 1) + "&humidity=" + 
                        String(humidity, 1);

    http.begin(client, serverPath);
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  } else {
    Serial.println("WiFi Disconnected");
  }

  delay(3000); // Delay before next read
}