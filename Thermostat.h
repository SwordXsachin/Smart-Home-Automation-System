#pragma once
#include "Device.h"

class Thermostat : public Device {
private:
    double temperature;
public:
    Thermostat(int id, const std::string& name, double temperature = 24.0);
    std::string getType() const override;
    void setTemperature(double value);
    double getTemperature() const;
    void display() const override;
    std::string saveLine() const override;
    void loadExtra(const std::string& data) override;
};
