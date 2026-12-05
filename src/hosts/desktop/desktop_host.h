#pragma once

#include "hosts/shared/host.h"

#include <chrono>

class DesktopHost : public Host {
public:
    void startProgram() override;
    void debugPrint(const std::string& text) override;
    int pinMode(int pin, int mode) override;
    int digitalWrite(int pin, int value) override;
    int digitalRead(int pin) override;
    int analogWrite(int pin, double value) override;
    double analogRead(int pin) override;
    int timeDelay(double milliseconds) override;
    double timeMillis() override;

private:
    std::chrono::steady_clock::time_point programStart_;
};