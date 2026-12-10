# Project Description: GPS-Based Bus Tracking System

## 1. Objective

To develop an academic prototype that obtains a bus's geographic position using a GPS receiver, transmits the location through an ESP8266 over Wi-Fi, stores the readings in ThingSpeak, and displays the latest position and recent route on a browser-based map.

## 2. Working principle

1. The GPS receiver obtains location information from GPS satellites.
2. The ESP8266 reads the GPS serial data using the TinyGPS++ library.
3. The ESP8266 connects to a configured Wi-Fi network.
4. Latitude, longitude and speed are sent to ThingSpeak.
5. The web dashboard requests the latest channel feed.
6. Leaflet displays the bus marker and route over OpenStreetMap tiles.

## 3. Main components

- ESP8266 NodeMCU: microcontroller and Wi-Fi connectivity.
- GPS receiver: geographic coordinates and speed.
- ThingSpeak: cloud channel used to store incoming readings.
- Web dashboard: HTML, CSS and JavaScript interface.
- Leaflet and OpenStreetMap: map rendering and map tiles.

## 4. Data fields

| ThingSpeak field | Data |
|---|---|
| Field 1 | Latitude |
| Field 2 | Longitude |
| Field 3 | Speed (km/h) |

## 5. Dashboard functions

The dashboard displays latitude, longitude, speed, the timestamp of the latest GPS reading, the bus marker, a route line and an estimated distance calculated from available feed history. It applies simple filters to reduce the effect of small stationary GPS drift and implausible jumps.

## 6. Scope and limitations

This implementation demonstrates the basic IoT data path for a single-bus tracking prototype. The distance value is reconstructed from the feed history returned by ThingSpeak and should not be treated as a permanent odometer. GPS accuracy depends on reception conditions. The current firmware uses a blocking Wi-Fi connection loop and does not verify the server's write response. The prototype is not intended for production fleet operations or safety-critical use.

## 7. Future scope

Possible extensions include robust Wi-Fi reconnection, server-response validation, persistent trip distance, multiple bus tracking, authenticated access, improved GPS filtering and field testing across different routes.
