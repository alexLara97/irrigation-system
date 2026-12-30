#include "MqttManager.hpp"
#include <WiFi.h>

MqttManager::MqttManager(const char* server, const uint16_t port, const char* clientId)
: client_(wifiClient_), clientId_(clientId)
{
    client_.setServer(server, port);
}

bool MqttManager::connect()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        return false;
    }
    if (client_.connect(clientId_)) 
    {
        Serial.println("MQTT connected");
        return true;
    }
    Serial.println("MQQTT connection failed");
    return false;
}

void MqttManager::update()
{
    if (client_.connected()) {
        client_.loop();
        return;
    }
    const unsigned long now = millis();
    if (now - lastReconnectAttempt_ >= 5000) {
        lastReconnectAttempt_ = now;
        connect();
    }
}

bool MqttManager::connected()
{
    return client_.connected();
}

bool MqttManager::publish(const char* topic, const char* payload, bool retained)
{
    if (!client_.connected())
    {
        return false;
    }
    return client_.publish(topic, payload, retained);
}

bool MqttManager::publish(const char* topic, const String& payload, bool retained)
{
    return publish(topic, payload.c_str(), retained);
}