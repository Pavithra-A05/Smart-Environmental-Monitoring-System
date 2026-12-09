/*
  Smart Environmental Monitoring System
  ESP8266 NodeMCU + DHT11 + AWS IoT Core (MQTT)

  IMPORTANT:
  - Replace the Wi-Fi and AWS placeholders locally before running on hardware.
  - Never publish real Wi-Fi passwords, AWS device certificates, or private keys.
  - This file is self-contained: it does NOT require secrets.h.
*/

#include <ESP8266WiFi.h>
#include <WiFiClientSecureBearSSL.h>
#include <PubSubClient.h>
#include <time.h>
#include <DHT.h>

// -------------------- Hardware --------------------
#define DHTPIN D4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// -------------------- Wi-Fi placeholders --------------------
const char* WIFI_SSID = "VELAMMAL HOUSE";
const char* WIFI_PASSWORD = "vel12345678";

// -------------------- AWS IoT placeholders --------------------
const char* AWS_ENDPOINT = "YOUR_AWS_IOT_ENDPOINT";
const unsigned int AWS_PORT = 8883;

const char* MQTT_CLIENT_ID = "ESP8266_Device";
const char* PUBLISH_TOPIC = "esp8266/pub";
const char* SUBSCRIBE_TOPIC = "esp8266/receive";

/*
  Paste the Amazon Root CA, your active AWS IoT device certificate,
  and its matching private key into these strings on your LOCAL copy.

  Do not commit real device credentials/private keys to a public repository.
*/
static const char AWS_ROOT_CA[] PROGMEM = R"EOF(
PASTE_AMAZON_ROOT_CA_CERTIFICATE_HERE
)EOF";

static const char AWS_DEVICE_CERT[] PROGMEM = R"EOF(
PASTE_DEVICE_CERTIFICATE_HERE
)EOF";

static const char AWS_PRIVATE_KEY[] PROGMEM = R"EOF(
PASTE_MATCHING_DEVICE_PRIVATE_KEY_HERE
)EOF";

// -------------------- MQTT objects --------------------
BearSSL::WiFiClientSecure secureClient;
PubSubClient mqttClient(secureClient);

const unsigned long SENSOR_INTERVAL_MS = 5000UL;
const unsigned long RECONNECT_INTERVAL_MS = 5000UL;

unsigned long lastSensorRead = 0;
unsigned long lastReconnectAttempt = 0;
bool timeSynchronized = false;

// -------------------- MQTT callback --------------------
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message received on ");
  Serial.print(topic);
  Serial.print(": ");

  for (unsigned int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

// -------------------- Wi-Fi connection --------------------
bool connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  Serial.println("Connecting to Wi-Fi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 30000UL) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi connection failed.");
    return false;
  }

  Serial.println("Wi-Fi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  return true;
}

// -------------------- Time synchronization --------------------
bool synchronizeTime() {
  Serial.println("Synchronizing time...");
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");

  unsigned long startTime = millis();
  time_t now = time(nullptr);

  while (now < 1700000000 &&
         millis() - startTime < 30000UL) {
    delay(500);
    now = time(nullptr);
    Serial.print(".");
  }

  Serial.println();

  if (now < 1700000000) {
    Serial.println("Time synchronization failed.");
    return false;
  }

  Serial.println("Time synchronized.");
  return true;
}

// -------------------- AWS IoT MQTT connection --------------------
bool connectAWS() {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  if (!timeSynchronized) {
    timeSynchronized = synchronizeTime();
    if (!timeSynchronized) {
      return false;
    }
  }

  BearSSL::X509List rootCA(AWS_ROOT_CA);
  BearSSL::X509List deviceCertificate(AWS_DEVICE_CERT);
  BearSSL::PrivateKey devicePrivateKey(AWS_PRIVATE_KEY);

  secureClient.setTrustAnchors(&rootCA);
  secureClient.setClientRSACert(&deviceCertificate, &devicePrivateKey);
  secureClient.setTimeout(15000);

  mqttClient.setServer(AWS_ENDPOINT, AWS_PORT);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setKeepAlive(60);

  Serial.println("Connecting to AWS IoT Core...");

  if (!mqttClient.connect(MQTT_CLIENT_ID)) {
    Serial.print("AWS IoT MQTT connection failed. State: ");
    Serial.println(mqttClient.state());
    return false;
  }

  Serial.println("AWS IoT Core connected.");

  if (mqttClient.subscribe(SUBSCRIBE_TOPIC)) {
    Serial.print("Subscribed to: ");
    Serial.println(SUBSCRIBE_TOPIC);
  } else {
    Serial.println("MQTT subscription failed.");
  }

  return true;
}

// -------------------- Read and publish sensor data --------------------
void publishSensorReadings() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 reading failed. Skipping publish.");
    return;
  }

  char payload[100];
  int payloadLength = snprintf(
    payload,
    sizeof(payload),
    "{\"temperature\":%.2f,\"humidity\":%.2f}",
    temperature,
    humidity
  );

  if (payloadLength <= 0 || payloadLength >= (int)sizeof(payload)) {
    Serial.println("JSON payload formatting failed.");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  if (mqttClient.publish(PUBLISH_TOPIC, payload)) {
    Serial.print("Sensor data published: ");
    Serial.println(payload);
  } else {
    Serial.println("MQTT publish failed.");
  }
}

// -------------------- Setup --------------------
void setup() {
  Serial.begin(115200);
  delay(1000);

  dht.begin();

  if (connectWiFi()) {
    connectAWS();
  }
}

// -------------------- Main loop --------------------
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    timeSynchronized = false;

    if (!connectWiFi()) {
      delay(RECONNECT_INTERVAL_MS);
      return;
    }
  }

  if (!mqttClient.connected()) {
    unsigned long now = millis();

    if (now - lastReconnectAttempt >= RECONNECT_INTERVAL_MS) {
      lastReconnectAttempt = now;
      connectAWS();
    }
  } else {
    mqttClient.loop();
  }

  unsigned long now = millis();

  if (now - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = now;

    if (mqttClient.connected()) {
      publishSensorReadings();
    } else {
      Serial.println("MQTT disconnected. Sensor data not published.");
    }
  }

  delay(10);
}
