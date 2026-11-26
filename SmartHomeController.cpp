#include "SmartHomeController.h"
#include "Light.h"
#include "Fan.h"
#include "Thermostat.h"
#include "SecuritySystem.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <limits>

SmartHomeController::SmartHomeController(const std::string& fileName) : dataFile(fileName) {
    devices.push_back(std::make_unique<Light>(1, "Living Room Light", 70));
    devices.push_back(std::make_unique<Fan>(2, "Bedroom Fan", 2));
    devices.push_back(std::make_unique<Thermostat>(3, "Main Thermostat", 24.0));
    devices.push_back(std::make_unique<SecuritySystem>(4, "Front Door Security"));
    load();
}

Device* SmartHomeController::findDevice(int id) {
    for (auto& device : devices) if (device->getId() == id) return device.get();
    return nullptr;
}

void SmartHomeController::showDevices() const {
    std::cout << "\n--- Smart Home Devices ---\n";
    for (const auto& device : devices) device->display();
}

void SmartHomeController::controlDevice() {
    showDevices();
    std::cout << "\nEnter device ID: ";
    int id;
    if (!(std::cin >> id)) {
        std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n"; return;
    }
    Device* device = findDevice(id);
    if (!device) { std::cout << "Device ID not found.\n"; return; }

    std::cout << "1. Turn ON\n2. Turn OFF\n";
    if (dynamic_cast<Light*>(device)) std::cout << "3. Set brightness (0-100)\n";
    if (dynamic_cast<Fan*>(device)) std::cout << "3. Set speed (0-5)\n";
    if (dynamic_cast<Thermostat*>(device)) std::cout << "3. Set temperature (16-30 C)\n";
    if (dynamic_cast<SecuritySystem*>(device)) std::cout << "3. Trigger alarm (only when armed)\n4. Reset alarm\n";
    std::cout << "Choice: ";
    int choice;
    if (!(std::cin >> choice)) {
        std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n"; return;
    }
    if (choice == 1) {
        if (auto* s = dynamic_cast<SecuritySystem*>(device)) s->arm(); else device->turnOn();
        std::cout << device->getName() << " turned ON.\n";
    } else if (choice == 2) {
        if (auto* s = dynamic_cast<SecuritySystem*>(device)) s->disarm(); else device->turnOff();
        std::cout << device->getName() << " turned OFF.\n";
    } else if (choice == 3) {
        if (auto* light = dynamic_cast<Light*>(device)) {
            int v; std::cout << "Brightness (0-100): "; if (std::cin >> v) light->setBrightness(v); else { std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
        } else if (auto* fan = dynamic_cast<Fan*>(device)) {
            int v; std::cout << "Speed (0-5): "; if (std::cin >> v) fan->setSpeed(v); else { std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
        } else if (auto* t = dynamic_cast<Thermostat*>(device)) {
            double v; std::cout << "Temperature (16-30 C): "; if (std::cin >> v) t->setTemperature(v); else { std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
        } else if (auto* s = dynamic_cast<SecuritySystem*>(device)) {
            s->triggerAlarm();
            std::cout << (s->isAlarmTriggered() ? "ALARM TRIGGERED!\n" : "Arm the security system first.\n");
        } else std::cout << "Option not available for this device.\n";
    } else if (choice == 4) {
        if (auto* s = dynamic_cast<SecuritySystem*>(device)) { s->resetAlarm(); std::cout << "Alarm reset.\n"; }
        else std::cout << "Invalid choice.\n";
    } else std::cout << "Invalid choice.\n";
}

void SmartHomeController::save() const {
    std::ofstream file(dataFile);
    if (!file) { std::cout << "Warning: settings could not be saved.\n"; return; }
    for (const auto& device : devices) file << device->saveLine() << '\n';
    std::cout << "Settings saved to " << dataFile << ".\n";
}

void SmartHomeController::load() {
    std::ifstream file(dataFile);
    if (!file) return;
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idText, type, name, onText, extra;
        if (!std::getline(ss, idText, '|') || !std::getline(ss, type, '|') ||
            !std::getline(ss, name, '|') || !std::getline(ss, onText, '|') ||
            !std::getline(ss, extra)) continue;
        try {
            Device* device = findDevice(std::stoi(idText));
            if (!device || device->getType() != (type == "SecuritySystem" ? "Security System" : type)) continue;
            if (onText == "1") device->turnOn(); else device->turnOff();
            device->loadExtra(extra);
        } catch (...) { /* Ignore malformed saved rows. */ }
    }
}

void SmartHomeController::run() {
    int choice = 0;
    do {
        std::cout << "\n========== SMART HOME AUTOMATION SYSTEM ==========\n"
                  << "1. View all devices\n"
                  << "2. Control a device\n"
                  << "3. Save settings\n"
                  << "0. Save and Exit\n"
                  << "Enter choice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a number.\n";
            choice = -1; // failed input sets choice to 0, which would exit the loop
            continue;
        }
        switch (choice) {
            case 1: showDevices(); break;
            case 2: controlDevice(); break;
            case 3: save(); break;
            case 0: save(); std::cout << "Thank you for using Smart Home Automation System!\n"; break;
            default: std::cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
}
