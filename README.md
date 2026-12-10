# GPS-Based Bus Tracking System

An academic proof-of-concept that sends GPS coordinates from an ESP8266 to ThingSpeak and displays the latest bus position and recent route on a web map.

## Project flow

GPS receiver → ESP8266 → Wi-Fi → ThingSpeak → Web dashboard (Leaflet + OpenStreetMap)

## Hardware

- ESP8266 NodeMCU development board
- UART GPS receiver (for example, a compatible 9600-baud GPS module)
- USB power/programming connection
- Jumper wires

## Software and services

- Arduino IDE
- TinyGPS++ library
- ThingSpeak channel
- HTML, CSS and JavaScript
- Leaflet map library
- OpenStreetMap map tiles

## Wiring (ESP8266 NodeMCU)

| GPS module | ESP8266 |
|---|---|
| TX | D2 (GPIO4 / software serial RX) |
| RX | D1 (GPIO5 / software serial TX) |
| GND | GND |
| VCC | Use the voltage supported by your exact GPS module |

Check the GPS module's voltage requirements before connecting its VCC pin. Do not assume every GPS board accepts 5 V.

## ThingSpeak field mapping

The firmware sends:
- `field1`: latitude
- `field2`: longitude
- `field3`: speed in km/h

The dashboard reads public feed data from channel `3115935`. The channel must be configured to expose read access for the dashboard to fetch its feeds.

## Setup

1. Create or open a ThingSpeak channel.
2. Configure fields 1–3 for latitude, longitude and speed.
3. Copy your channel Write API Key for the firmware.
4. Open `Arduino_Code/Bus_Tracking.ino` in Arduino IDE.
5. Install the TinyGPS++ library and select the correct ESP8266 board and port.
6. Replace `YOUR_WIFI_NAME`, `YOUR_WIFI_PASSWORD` and `YOUR_WRITE_API_KEY` on your own computer. Never commit real credentials.
7. Upload the sketch and check Serial Monitor at 115200 baud.
8. Open `Web_Dashboard/index.html` in a browser with internet access.

If you use a different ThingSpeak channel, update `CHANNEL_ID` in the dashboard.

## Dashboard features

- Live/latest latitude and longitude from ThingSpeak
- GPS speed display
- Bus marker and route line on an OpenStreetMap-based Leaflet map
- Estimated travelled distance reconstructed from the feed history
- Basic filtering of small GPS drift and implausible jumps
- Last GPS timestamp and stale-data status
- Responsive layout for mobile and desktop screens

## Important limitations

- This is an academic prototype, not a production-ready fleet tracking or safety system.
- The displayed distance is reconstructed from the available ThingSpeak feed history (up to 1000 records requested by the page). It is not a permanent odometer; older records outside the returned history are not included.
- GPS accuracy can vary with antenna placement, sky visibility and environmental conditions. Small drift filtering cannot eliminate all GPS errors.
- The firmware uses a blocking Wi-Fi connection loop and a fixed delay. It does not implement robust Wi-Fi reconnection or validate the ThingSpeak HTTP response.
- The dashboard checks for updates every 15 seconds; the firmware sketch waits 20 seconds after sending a location.
- Public channel read access means feed data can be viewed by others. Do not place private information in the channel.

## Future improvements

- Add Wi-Fi reconnection and non-blocking scheduling.
- Check and report the ThingSpeak write response.
- Add persistent distance storage and trip/session reset.
- Add multiple bus IDs and a fleet overview.
- Add authentication and access controls before handling private fleet data.
- Test GPS performance over varied routes and conditions.

## Repository structure

```text
GPS-Based-Bus-Tracking-System/
├── README.md
├── Arduino_Code/
│   └── Bus_Tracking.ino
├── Web_Dashboard/
│   └── index.html
└── Documentation/
    └── Project_Description.md
```
