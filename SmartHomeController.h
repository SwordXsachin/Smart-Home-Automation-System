#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Device.h"

class SmartHomeController {
private:
    std::vector<std::unique_ptr<Device>> devices;
    std::string dataFile;
    Device* findDevice(int id);
    void showDevices() const;
    void save() const;
    void load();
    void controlDevice();
public:
    explicit SmartHomeController(const std::string& fileName = "smart_home_data.txt");
    void run();
};
