#include <TinyGPS++.h>
#include <SoftwareSerial.h>
#include <ESP8266WiFi.h>

// Replace these placeholders locally. Do not publish real credentials.
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

const char* host = "api.thingspeak.com";
String apiKey = "YOUR_WRITE_API_KEY";

TinyGPSPlus gps;

// ESP8266 NodeMCU wiring:
// GPS TX -> D2 (GPIO4), GPS RX -> D1 (GPIO5), GND -> GND
SoftwareSerial gpsSerial(D2, D1);

void setup()
{
  Serial.begin(115200);
  gpsSerial.begin(9600);

  Serial.println();
  Serial.println("Connecting WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
}

void loop()
{
  while (gpsSerial.available())
  {
    gps.encode(gpsSerial.read());
  }

  if (gps.location.isUpdated())
  {
    float latitude = gps.location.lat();
    float longitude = gps.location.lng();
    float speedKmph = gps.speed.kmph();

    Serial.println("Location Updated");
    Serial.print("Latitude: ");
    Serial.println(latitude, 6);
    Serial.print("Longitude: ");
    Serial.println(longitude, 6);
    Serial.print("Speed: ");
    Serial.println(speedKmph);

    WiFiClient client;

    if (client.connect(host, 80))
    {
      String url = "/update?api_key=" + apiKey;
      url += "&field1=" + String(latitude, 6);
      url += "&field2=" + String(longitude, 6);
      url += "&field3=" + String(speedKmph);

      client.print(String("GET ") + url +
                   " HTTP/1.1\r\n" +
                   "Host: " + host + "\r\n" +
                   "Connection: close\r\n\r\n");

      Serial.println("Data Sent To ThingSpeak");
    }

    client.stop();

    // ThingSpeak free channels generally require at least 15 seconds
    // between updates. This sketch waits 20 seconds.
    delay(20000);
  }
}
