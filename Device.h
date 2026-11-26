#pragma once
#include <string>

class Device {
protected:
    int id;
    std::string name;
    bool isOn;
public:
    Device(int deviceId, const std::string& deviceName);
    virtual ~Device() = default;
    int getId() const;
    std::string getName() const;
    bool getIsOn() const;
    virtual std::string getType() const = 0;
    virtual void turnOn();
    virtual void turnOff();
    virtual void display() const;
    virtual std::string saveLine() const = 0;
    virtual void loadExtra(const std::string& data);
};
