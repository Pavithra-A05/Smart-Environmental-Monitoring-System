# Smart Environmental Monitoring System

## Project Overview
An IoT-based project that measures temperature and humidity using a DHT11 sensor connected to an ESP8266 NodeMCU. Sensor readings are sent to AWS IoT Core using MQTT over a secure TLS connection.

## Hardware
- ESP8266 NodeMCU
- DHT11 temperature and humidity sensor
- DHT11 data pin: D4

## Technologies
- Arduino IDE
- ESP8266WiFi
- BearSSL secure Wi-Fi client
- PubSubClient (MQTT)
- DHT sensor library
- AWS IoT Core
- AWS DynamoDB through the configured AWS IoT Rule

## Working
1. ESP8266 connects to Wi-Fi.
2. The device synchronizes time using NTP.
3. The device connects to AWS IoT Core using MQTT/TLS on port 8883.
4. DHT11 measures temperature and humidity.
5. The readings are formatted as JSON and published to `esp8266/pub`.
6. The device subscribes to `esp8266/receive`.
7. An AWS IoT Rule can route matching messages to DynamoDB when configured.

## Example Payload
```json
{
  "temperature": 30.80,
  "humidity": 71.00
}
```

## Arduino Libraries
Install these libraries:
- PubSubClient
- DHT sensor library (Adafruit)
- Adafruit Unified Sensor

Also install the ESP8266 board package.

## Setup
1. Open `Smart_environment.ino` in Arduino IDE.
2. Replace the Wi-Fi and AWS placeholder values in the sketch on your local computer.
3. Add the Amazon Root CA, active device certificate, and matching private key locally.
4. Select **NodeMCU 1.0 (ESP-12E Module)** under Tools > Board.
5. Verify the sketch, then upload it to the ESP8266.

## MQTT Topics
- Publish: `esp8266/pub`
- Subscribe: `esp8266/receive`

## Security
This repository sketch contains placeholders only. Do not commit real Wi-Fi passwords, AWS device certificates, or private keys. If credentials have already been exposed, replace or deactivate them before use.

## Project Domain
Internet of Things (IoT) and Cloud Computing.
## Project Screenshots

### Live Monitoring Dashboard
![Dashboard](Dashboard-1.webp.png)

### Environmental Monitoring History
![Dashboard History](Dashboard-2.webp.png)

### AWS DynamoDB Data
![DynamoDB](DynamoDB-Data.webp.png)

### MQTT Connection
![MQTT](MQTT-Connection.webp.png)

### Serial Monitor Output
![Serial Monitor](Serial-Monitor.png.png)
