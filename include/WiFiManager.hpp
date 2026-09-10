#ifndef WIFI_MANAGER_HPP
#define WIFI_MANAGER_HPP

#include <WiFi.h>

class WifiManager {
public:
    WifiManager(        
        const IPAddress& local_ip, 
        const IPAddress& gateway = IPAddress(192, 168, 10, 1), 
        const IPAddress& subnet = IPAddress(255, 255, 255, 0), 
        const IPAddress& primaryDNS = IPAddress(192, 168, 10, 17), 
        const IPAddress& secundaryDNS = IPAddress(8, 8, 8, 8)
        );
    bool connect(const char *ssid, const char *password);
private:
    IPAddress local_IP_;
    IPAddress gateway_;
    IPAddress subnet_;
    IPAddress primaryDNS_;
    IPAddress secundaryDNS_;
};

#endif