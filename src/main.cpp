#include <Arduino.h>
#include "WiFiManager.hpp"
#include "MqttManager.hpp"
#include "config.hpp"

const int MOJADO = 1600; // [1300 - 1700]
const int SECO = 2000;   // [1800 - 2000]

const uint8_t  pin_water_pump = 16;
const uint8_t pin_molsture_sensor = 34;

MqttManager mqtt = MqttManager(Config::MQTT_SERVER, Config::MQTT_PORT, Config::MQTT_CLIENT_ID);

void setup() {
    Serial.begin(115200);
    analogSetPinAttenuation(pin_molsture_sensor, ADC_11db); // rango hasta ~3,3 V
    
    pinMode(pin_water_pump, OUTPUT);
    // Wifi connect
    WifiManager wifi = WifiManager(Config::LOCAL_IP);
    wifi.connect(Config::WIFI_SSID, Config::WIFI_PASSWORD);
    
    // Mqtt connect
    if (!mqtt.connect())
    {
        Serial.println("MQTT is not available");
    }
}

void loop() {

    mqtt.update();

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
        if (mqtt.publish(Config::MQTT_TOPIC_SENSOR, String(sensor_value))
        {
            Serial.println("Data Published in MQTT");
        } else 
        {
            Serial.println("MQTT publish failed (not connected)");
        }

        // Determinacion necesidad de riego

    }
    delay(1000);
    
}