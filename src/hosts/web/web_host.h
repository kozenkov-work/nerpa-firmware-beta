#pragma once

#include "hosts/shared/host.h"

#include <functional>
#include <unordered_map>

class WebHost : public Host {
public:
    using Print = std::function<void(const std::string&)>;

    using ReadPin = std::function<double(int pin, bool analog, double value)>;

    WebHost(Print print, ReadPin readPin);

    void debugPrint(const std::string& text) override;
    int pinMode(int pin, int mode) override;
    int digitalWrite(int pin, int value) override;
    int digitalRead(int pin) override;
    int analogWrite(int pin, int value) override;
    int analogRead(int pin) override;

private:
    std::int64_t monotonicUs() const override;

    struct Pin {
        int mode = 0;
        int digital = 0;
        int analog = 0;
    };

    Print print_;
    ReadPin readPin_;
    std::unordered_map<int, Pin> pins_;
};
