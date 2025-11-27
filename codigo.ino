#include <WiFi.h>
#include "UbidotsEsp32Mqtt.h"

/****************************************
  * Define Constants
  ****************************************/
const char *UBIDOTS_TOKEN = "BBUS-eQCQ2BCFViOoh2meuGP8Ud6weuaHDN";
const char *WIFI_SSID    = "Inteli.Iot";
const char *WIFI_PASS    = "%(Yk(sxGMtvFEs.3";
const char *DEVICE_LABEL = "esp32-ponderada";
const char *VARIABLE_LABEL = "wifi_rssi_dbm";

const int PUBLISH_FREQUENCY = 1000;

unsigned long timer = 0;

Ubidots ubidots(UBIDOTS_TOKEN);

void callback(char *topic, byte *payload, unsigned int length) {
  Serial.print("Message arrived ["); Serial.print(topic); Serial.print("] ");
  for (unsigned int i = 0; i < length; i++) Serial.print((char)payload[i]);
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  ubidots.setDebug(true);
  ubidots.connectToWifi(WIFI_SSID, WIFI_PASS);
  ubidots.setCallback(callback);
  ubidots.setup();
  ubidots.reconnect();
  timer = millis();
}

void loop() {
  if (!ubidots.connected()) ubidots.reconnect();

  if ((millis() - timer) > PUBLISH_FREQUENCY) {
    long rssi = WiFi.RSSI();
    Serial.print("WiFi RSSI: ");
    Serial.print(rssi);
    Serial.println(" dBm");

    ubidots.add(VARIABLE_LABEL, rssi);
    ubidots.publish(DEVICE_LABEL);
    timer = millis();
  }

  ubidots.loop();
}