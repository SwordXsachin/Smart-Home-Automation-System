#include "Device.h"
#include <iostream>

Device::Device(int deviceId, const std::string& deviceName)
    : id(deviceId), name(deviceName), isOn(false) {}

int Device::getId() const { return id; }
std::string Device::getName() const { return name; }
bool Device::getIsOn() const { return isOn; }
void Device::turnOn() { isOn = true; }
void Device::turnOff() { isOn = false; }

void Device::display() const {
    std::cout << "[" << id << "] " << getType() << " - " << name
              << " | Status: " << (isOn ? "ON" : "OFF");
}

void Device::loadExtra(const std::string&) {}
