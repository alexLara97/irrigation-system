#ifndef MOLSTURE_SENSOR_HPP
#define MOLSTURE_SENSOR_HPP

class MolstureSensor {
public:
    MolstureSensor();
    float read();
private:
    int sensor_pin_;
    float sensor_value_;
};

#endif