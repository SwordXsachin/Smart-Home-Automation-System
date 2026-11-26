#pragma once
#include "Device.h"

class SecuritySystem : public Device {
private:
    bool alarmTriggered;
public:
    SecuritySystem(int id, const std::string& name);
    std::string getType() const override;
    void arm();
    void disarm();
    bool isAlarmTriggered() const;
    void triggerAlarm();
    void resetAlarm();
    void display() const override;
    std::string saveLine() const override;
    void loadExtra(const std::string& data) override;
};
