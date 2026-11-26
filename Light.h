#pragma once
#include "Device.h"

class Light : public Device {
private:
    int brightness;
public:
    Light(int id, const std::string& name, int brightness = 70);
    std::string getType() const override;
    void setBrightness(int value);
    int getBrightness() const;
    void display() const override;
    std::string saveLine() const override;
    void loadExtra(const std::string& data) override;
};
