
#define BLYNK_TEMPLATE_ID "TMPL6GjGqfRSd"
#define BLYNK_TEMPLATE_NAME "smart irrigation system 1"
#define BLYNK_AUTH_TOKEN "mWdmZk-oH3D6Nky8xF5VcAnanhnysnCO"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
char ssid[] = "ALHN-FC75-5";
char pass[] = "RzFfNHAs3Z";

// DHT settings
#define DHTPIN D2        // DHT11 data pin connected to D2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Relay
#define RELAY_PIN D1     // Relay connected to D1

// Timer for periodic updates
BlynkTimer timer;

// Function to send sensor data
void sendSensorData() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Error handling
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT11 sensor!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // Send to Blynk app on virtual pins
  Blynk.virtualWrite(V0, temperature);  // Example: Virtual pin V5
  Blynk.virtualWrite(V1, humidity);     // Example: Virtual pin V6
}

// Blynk button to control relay (e.g., on V0)
BLYNK_WRITE(V0) {
  int value = param.asInt(); // 0 or 1
  digitalWrite(RELAY_PIN, value);

  Serial.println(value == 1 ? "Relay ON" : "Relay OFF");
}

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Default relay OFF

  dht.begin();

  // Run `sendSensorData()` every 5 seconds
  timer.setInterval(5000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}
