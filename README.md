# Smart Environmental Monitoring System

## Project Overview
The Smart Environmental Monitoring System is an IoT-based project developed to monitor environmental conditions such as temperature and humidity using sensor technology and cloud computing.

## Objective
To collect environmental data and enable cloud-based monitoring of temperature and humidity.

## Technologies Used
- ESP8266 NodeMCU
- DHT11 Temperature and Humidity Sensor
- AWS IoT Core
- MQTT Protocol
- AWS DynamoDB
- Web Dashboard

## Working Principle
1. The DHT11 sensor collects temperature and humidity data.
2. ESP8266 NodeMCU processes the collected sensor data.
3. MQTT protocol transfers the data to AWS IoT Core.
4. AWS IoT Rules process the incoming data.
5. Sensor data is stored in AWS DynamoDB.
6. The collected data is displayed through a web dashboard.

## Key Features
- Temperature monitoring
- Humidity monitoring
- Cloud-based data storage
- MQTT-based communication
- Web-based monitoring

## Project Outcome
Developed an IoT-based environmental monitoring system by integrating sensor technology with AWS cloud services.

## Project Domain
Internet of Things (IoT) and Cloud Computing.

## Project Screenshots

### AWS IoT Core - MQTT Connection
![MQTT Connection](MQTT-Connection.webp.png)

### AWS DynamoDB - Sensor Readings
![DynamoDB](DynamoDB-Data.webp.png)

### Environmental Monitoring Dashboard
![Dashboard 1](Dashboard-1.webp.png)

![Dashboard 2](Dashboard-2.webp.png)

### Serial Monitor Output
![Serial Monitor](Serial-Monitor.png.png)
