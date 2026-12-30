#ifndef MQTT_MANAGER_HPP
#define MQTT_MANAGER_HPP

#include <Arduino.h>
#include <WiFiClient.h>
#include <PubSubClient.h>

class MqttManager 
{
public:
    MqttManager(const char* server, const uint16_t port, const char* clientId);

    bool connect();
    void update();      // Client.loop + reconexion no bloqueante
    bool connected();

    bool publish(const char* topic, const char* payload, bool retained = false);
    bool publish(const char* topic, const String& payload, bool retained = false);
private:
    WiFiClient wifiClient_;
    PubSubClient client_;
    const char* clientId_;
    unsigned long lastReconnectAttempt_ = 0;
};



#endif