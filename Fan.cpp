#include "Fan.h"
#include <algorithm>
#include <iostream>
#include <sstream>

Fan::Fan(int id, const std::string& name, int value)
    : Device(id, name), speed(std::clamp(value, 0, 5)) {}
std::string Fan::getType() const { return "Fan"; }
void Fan::setSpeed(int value) { speed = std::clamp(value, 0, 5); }
int Fan::getSpeed() const { return speed; }
void Fan::display() const {
    Device::display();
    std::cout << " | Speed: " << speed << "/5\n";
}
std::string Fan::saveLine() const {
    std::ostringstream out;
    out << id << "|Fan|" << name << "|" << isOn << "|" << speed;
    return out.str();
}
void Fan::loadExtra(const std::string& data) {
    try { setSpeed(std::stoi(data)); } catch (...) {}
}
