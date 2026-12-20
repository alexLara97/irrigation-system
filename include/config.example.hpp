#pragma once

#include <IPAddress.h>

namespace Config {
    constexpr const char* WIFI_SSID = "TU_SSID";
    constexpr const char* WIFI_PASSWORD = "TU_PASSWORD";
    constexpr const char* MQTT_SERVER = "192.168.10.17";
    constexpr uint16_t MQTT_PORT = 1883;

    const IPAddress LOCAL_IP(192, 168, 10, 28);
}
