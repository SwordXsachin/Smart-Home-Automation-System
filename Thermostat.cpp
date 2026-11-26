#include "Thermostat.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

Thermostat::Thermostat(int id, const std::string& name, double value)
    : Device(id, name), temperature(std::clamp(value, 16.0, 30.0)) {}
std::string Thermostat::getType() const { return "Thermostat"; }
void Thermostat::setTemperature(double value) { temperature = std::clamp(value, 16.0, 30.0); }
double Thermostat::getTemperature() const { return temperature; }
void Thermostat::display() const {
    Device::display();
    std::cout << " | Temperature: " << std::fixed << std::setprecision(1)
              << temperature << " C\n";
}
std::string Thermostat::saveLine() const {
    std::ostringstream out;
    out << id << "|Thermostat|" << name << "|" << isOn << "|" << temperature;
    return out.str();
}
void Thermostat::loadExtra(const std::string& data) {
    try { setTemperature(std::stod(data)); } catch (...) {}
}
