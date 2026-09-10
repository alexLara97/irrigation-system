#include <Arduino.h>
#include "WiFiManager.hpp"

const int pin_water_pump = 17;
const int pin_molsture_sensor = 16;

const char *ssid = "xxx";
const char *password = "xxxx";
WifiManager wifi(IPAddress(192, 168, 10, 28));

void setup() {
// Wifi connect
    wifi.connect(ssid, password);
}

void loop() {

}