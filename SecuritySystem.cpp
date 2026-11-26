#include "SecuritySystem.h"
#include <iostream>
#include <sstream>

SecuritySystem::SecuritySystem(int id, const std::string& name)
    : Device(id, name), alarmTriggered(false) {}
std::string SecuritySystem::getType() const { return "Security System"; }
void SecuritySystem::arm() { turnOn(); }
void SecuritySystem::disarm() { turnOff(); alarmTriggered = false; }
bool SecuritySystem::isAlarmTriggered() const { return alarmTriggered; }
void SecuritySystem::triggerAlarm() { if (isOn) alarmTriggered = true; }
void SecuritySystem::resetAlarm() { alarmTriggered = false; }
void SecuritySystem::display() const {
    Device::display();
    std::cout << " | Alarm: " << (alarmTriggered ? "TRIGGERED" : "Normal") << "\n";
}
std::string SecuritySystem::saveLine() const {
    std::ostringstream out;
    out << id << "|SecuritySystem|" << name << "|" << isOn << "|" << alarmTriggered;
    return out.str();
}
void SecuritySystem::loadExtra(const std::string& data) {
    alarmTriggered = (data == "1" || data == "true");
}
