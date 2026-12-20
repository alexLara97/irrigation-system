#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "WiFiManager.hpp"
#include "config.hpp"

const int MOJADO = 1600;
const int SECO = 2000;

const uint8_t  pin_water_pump = 16;
const uint8_t pin_molsture_sensor = 34;

WiFiClient espClient;
PubSubClient client(espClient);

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32_Sensor")) {
      Serial.println("MQTT connected");
    } else {
      delay(5000);
    }
  }
}

void setup() {
    Serial.begin(115200);
    analogSetPinAttenuation(pin_molsture_sensor, ADC_11db); // rango hasta ~3,3 V
    
    pinMode(pin_water_pump, OUTPUT);
    // Wifi connect
    WifiManager wifi = WifiManager(Config::LOCAL_IP);
    wifi.connect(Config::WIFI_SSID, Config::WIFI_PASSWORD);

    client.setServer(Config::MQTT_SERVER, Config::MQTT_PORT);
}

void loop() {

    if (!client.connected()) reconnect();
    client.loop();


    static unsigned long lastMsg = 0;
    if (millis() - lastMsg > 5000){
        lastMsg = millis();
        // Media de varias lecturas para reducir ruido
        long suma = 0;
        for (int i = 0; i < 16; i++) {
            suma += analogRead(pin_molsture_sensor);
            delay(5);
        }
        int sensor_value = suma / 16;
        Serial.println(sensor_value);
        // Data Published
        client.publish("casa/salon/yoshi", String(sensor_value).c_str());
        Serial.println("Data Published in MQTT");

        // Determinacion necesidad de riego

    }
    delay(1000);
    
}