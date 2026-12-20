#include "WiFiManager.hpp"

WifiManager::WifiManager(const IPAddress& local_ip, const IPAddress& gateway, const IPAddress& subnet, const IPAddress& primaryDNS, const IPAddress& secundaryDNS)
        :   
        local_IP_(local_ip), 
        gateway_(gateway),
        subnet_(subnet),
        primaryDNS_(primaryDNS),
        secundaryDNS_(secundaryDNS)
{
}

bool WifiManager::connect(const char *ssid, const char *password) {
    if (!WiFi.config(local_IP_, gateway_, subnet_, primaryDNS_, secundaryDNS_)) {
        return false;
    }
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    return true;
}