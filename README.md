# Smart Weather Station (ESP32 + DHT22 + I2C LCD)

An IoT weather station built with **ESP32**, a **DHT22** temperature and humidity sensor, and a **16x2 I2C LCD** display. It supports simulation on **Wokwi** as well as real ESP32 hardware, provides a built-in Arabic RTL web dashboard over Wi-Fi, and optionally logs readings to **ThingSpeak**.

## Features

- **Real-time Sensing:** Reads temperature (°C) and humidity (%) from a DHT22 sensor every 2 seconds (also supports DHT11 on physical hardware by changing `DHTTYPE`).
- **Local Display & Serial Output:** Shows live readings on a 16x2 I2C LCD (`0x27`) and prints logs to the Serial Monitor (`115200` baud).
- **Embedded Web Dashboard:** Runs an HTTP server on port `80` serving a responsive Arabic dashboard (`محطة الطقس الذكية`) that auto-refreshes every 3 seconds via `fetch('/data')`.
- **JSON API Endpoint:** Exposes `/data` returning current readings in JSON format.
- **ThingSpeak Integration (Optional):** Uploads `field1` (temperature) and `field2` (humidity) to ThingSpeak every 20 seconds when `TS_API_KEY` is configured.
- **Wokwi Ready:** Includes `diagram.json` and `libraries.txt` for instant simulation.

## Wiring Diagram

![Smart Weather Station Wiring Diagram](assets/wiring-diagram.png)

### Pin Connections

| Component | Pin | ESP32 Pin | Wire Color (Wokwi) |
| :--- | :--- | :--- | :--- |
| **DHT22 Sensor** | `VCC` | `3V3` | Red |
| | `SDA` (Data) | `GPIO 4` | Green |
| | `GND` | `GND` | Black |
| **LCD 16x2 (I2C, `0x27`)** | `VCC` | `5V` | Red |
| | `GND` | `GND` | Black |
| | `SDA` | `GPIO 21` | Blue |
| | `SCL` | `GPIO 22` | Yellow |

## Project Structure

```text
SmartWeatherStation/
├── assets/
│   └── wiring-diagram.png   # Circuit wiring diagram
├── sketch/
│   └── sketch.ino           # ESP32 firmware & embedded web dashboard
├── diagram.json             # Wokwi circuit configuration
├── libraries.txt            # Required external Arduino libraries
├── .gitignore
└── README.md
```

## Required Libraries

Listed in [`libraries.txt`](libraries.txt):

- `DHT sensor library`
- `Adafruit Unified Sensor`
- `LiquidCrystal I2C`

*(Uses standard ESP32 Arduino core libraries: `WiFi`, `WebServer`, `HTTPClient`, and `Wire`.)*

## Setup & Usage

### 1. Run in Wokwi Simulator
1. Open [Wokwi](https://wokwi.com/) and create/import an ESP32 project.
2. Use `sketch/sketch.ino`, `diagram.json`, and `libraries.txt` from this repository.
3. Start the simulation — it connects automatically to `Wokwi-GUEST` and displays readings on the LCD and Serial Monitor.

### 2. Run on Physical ESP32 Hardware
1. Install the required libraries via the Arduino Library Manager.
2. Open `sketch/sketch.ino` and configure the settings at the top of the file:
   - Set `WIFI_SSID` and `WIFI_PASS` to your Wi-Fi network credentials (if connecting to a physical router, you can remove the hardcoded channel `6` in `WiFi.begin(WIFI_SSID, WIFI_PASS, 6);`).
   - If using a DHT11 sensor instead of DHT22, change `#define DHTTYPE DHT22` to `DHT11`.
   - *(Optional)* Add your ThingSpeak Write API Key to `TS_API_KEY` (keep personal credentials out of public commits).
3. Upload the sketch to your **ESP32 DevKitC v4** (or compatible ESP32 board) and open the Serial Monitor at `115200` baud to view the assigned IP address.

### 3. Web Endpoints
Once connected to Wi-Fi, visit the ESP32 IP address shown on the LCD / Serial Monitor:
- `GET /` — Live web dashboard (`محطة الطقس الذكية`)
- `GET /data` — JSON response, e.g.:
  ```json
  {"temperature":24.0,"humidity":40}
  ```
