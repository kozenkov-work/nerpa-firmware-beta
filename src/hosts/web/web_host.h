#pragma once

#include "hosts/shared/host.h"

#include <functional>
#include <unordered_map>

class WebHost : public Host {
public:
    using Print = std::function<void(const std::string&)>;

    using ReadPin = std::function<double(int pin, bool analog, double value)>;

    WebHost(Print print, ReadPin readPin);

    void startProgram() override;
    void debugPrint(const std::string& text) override;
    int pinMode(int pin, int mode) override;
    int digitalWrite(int pin, int value) override;
    int digitalRead(int pin) override;
    int analogWrite(int pin, double value) override;
    double analogRead(int pin) override;
    int timeDelay(double milliseconds) override;
    double timeMillis() override;
    bool isWaiting();

private:
    struct Pin {
        int mode = 0;
        int digital = 0;
        double analog = 0.0;
    };

    Print print_;
    ReadPin readPin_;
    std::unordered_map<int, Pin> pins_;
    double programStart_ = 0.0;
    double delayUntil_ = 0.0;
};
