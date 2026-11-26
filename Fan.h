#pragma once
#include "Device.h"

class Fan : public Device {
private:
    int speed;
public:
    Fan(int id, const std::string& name, int speed = 1);
    std::string getType() const override;
    void setSpeed(int value);
    int getSpeed() const;
    void display() const override;
    std::string saveLine() const override;
    void loadExtra(const std::string& data) override;
};
