#include "Light.h"
#include <algorithm>
#include <iostream>
#include <sstream>

Light::Light(int id, const std::string& name, int value)
    : Device(id, name), brightness(std::clamp(value, 0, 100)) {}
std::string Light::getType() const { return "Light"; }
void Light::setBrightness(int value) { brightness = std::clamp(value, 0, 100); }
int Light::getBrightness() const { return brightness; }
void Light::display() const {
    Device::display();
    std::cout << " | Brightness: " << brightness << "%\n";
}
std::string Light::saveLine() const {
    std::ostringstream out;
    out << id << "|Light|" << name << "|" << isOn << "|" << brightness;
    return out.str();
}
void Light::loadExtra(const std::string& data) {
    try { setBrightness(std::stoi(data)); } catch (...) {}
}
