# Arduino ThingSpeak Environmental Webhook

An Arduino Nano 33 IoT project that reads temperature (DHT22) and ambient light level, then pushes the readings to a [ThingSpeak](https://thingspeak.com/) channel every 20 seconds using `ThingSpeak.writeFields()`.

## What it does

- Connects to WiFi.
- Reads temperature and humidity from a DHT22 sensor.
- Reads ambient light level from an analog light sensor and classifies it as `Dark` / `Dim` / `Light` / `Bright` / `Very bright`.
- Writes light level (field 1) and temperature (field 2) to a ThingSpeak channel every 20 seconds.

## Hardware required

- Arduino Nano 33 IoT
- DHT22 temperature/humidity sensor
- Analog light sensor (photoresistor)

## Wiring

| Component | Pin |
|---|---|
| DHT22 data | Digital pin 3 |
| Light sensor | Analog pin A0 |

## Setup

1. Install the required libraries in the Arduino IDE: `WiFiNINA`, `ThingSpeak`, `Adafruit Unified Sensor`, `DHT sensor library`.
2. Create a [ThingSpeak](https://thingspeak.com/) account and a channel with at least 2 fields.
3. Copy [`secrets.h.example`](secrets.h.example) to `secrets.h` and fill in:
   - Your WiFi SSID and password
   - Your ThingSpeak channel ID and Write API key

   `secrets.h` is gitignored and will never be committed.
4. Open `WriteMultipleFields.ino` in the Arduino IDE, select the Nano 33 IoT board, and upload.

## Security note

This project previously had a real WiFi password and ThingSpeak API key hardcoded directly in the sketch and committed to this public repo. Those credentials have since been rotated and the code now loads secrets from a gitignored `secrets.h` file. If you fork or reuse this code, never commit real credentials — always use a `secrets.h` (or equivalent) excluded via `.gitignore`.

## License

MIT
