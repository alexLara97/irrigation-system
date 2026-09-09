#ifndef WATER_PUMP_HPP
#define WATER_PUMP_HPP

class WaterPump {
public:
    WaterPump(const int pin);
    void activate();
    void desactivate();
private:
    int water_pin_;
};

#endif