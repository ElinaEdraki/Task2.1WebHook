#include <WiFiNINA.h>
#include "secrets.h"
#include "ThingSpeak.h"       
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

char ssid[] = "Nomi";           
char pass[] = "elina13841384%%"; 
WiFiClient client;

unsigned long myChannelNumber = 3296055;
const char * myWriteAPIKey = "HAT7GLYGMZ95AT76";

#define DHTPIN 3
#define DHTTYPE DHT22
#define LIGHT_SENSOR_PIN A0

DHT_Unified dht(DHTPIN, DHTTYPE);
uint32_t delayMS;

String myStatus = "";

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; } 

  dht.begin();
  Serial.println(F("DHTxx Unified Sensor Example"));

  sensor_t sensor;
  dht.temperature().getSensor(&sensor);
  delayMS = sensor.min_delay / 1000; 

  // Initialize ThingSpeak
  ThingSpeak.begin(client);
}


void loop() {
  // Connect or reconnect to WiFi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Connecting to WiFi: ");
    Serial.println(ssid);
    while (WiFi.status() != WL_CONNECTED) {
      WiFi.begin(ssid, pass);
      Serial.print(".");
      delay(5000);
    }
    Serial.println("\nConnected to WiFi.");
  }

  sensors_event_t event;
  float temperature = 0.0;
  float humidity = 0.0;

  dht.temperature().getEvent(&event);
  if (!isnan(event.temperature)) {
    temperature = event.temperature;
  } else {
    Serial.println("Error reading temperature!");
  }

  dht.humidity().getEvent(&event);
  if (!isnan(event.relative_humidity)) {
    humidity = event.relative_humidity;
  } else {
    Serial.println("Error reading humidity!");
  }

  int lightValue = analogRead(LIGHT_SENSOR_PIN);

  String lightStatus;
  if (lightValue < 40) lightStatus = "Dark";
  else if (lightValue < 800) lightStatus = "Dim";
  else if (lightValue < 2000) lightStatus = "Light";
  else if (lightValue < 3200) lightStatus = "Bright";
  else lightStatus = "Very bright";

  Serial.print("Temperature: "); Serial.print(temperature); Serial.println(" °C");
  Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
  Serial.print("Light: "); Serial.print(lightValue); Serial.print(" => "); Serial.println(lightStatus);

  ThingSpeak.setField(1, lightValue);
  ThingSpeak.setField(2, temperature);

  //myStatus = "Temp: " + String(temperature) + "°C, Hum: " + String(humidity) + "%, Light: " + lightStatus;
  //ThingSpeak.setStatus(myStatus);

  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (x == 200) {
    Serial.println("ThingSpeak update successful.");
  } else {
    Serial.println("Problem updating ThingSpeak. HTTP error code " + String(x));
  }

  delay(20000); // update every 20 seconds
}
