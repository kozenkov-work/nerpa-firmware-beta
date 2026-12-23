#pragma once

#include <cstdint>
#include <string>

#include "hosts/esp32/gpio/Controller.h"
#include "hosts/shared/host.h"

class Esp32Host final : public Host {
public:
    using ConsolePrinter = void (*)(void* context, const std::string& text);
    using StopChecker = bool (*)(void* context);

    Esp32Host(void* context, ConsolePrinter consolePrinter, StopChecker stopChecker);

    void startProgram() override;
    void debugPrint(const std::string& text) override;
    int pinMode(int pin, int mode) override;
    int digitalWrite(int pin, int value) override;
    int digitalRead(int pin) override;
    int analogWrite(int pin, int value) override;
    int analogRead(int pin) override;
    int timeDelay(double milliseconds) override;
    double timeMillis() override;
    bool shouldStop() override;

private:
    void* context_;
    ConsolePrinter consolePrinter_;
    StopChecker stopChecker_;
    std::int64_t programStartUs_ = 0;

    nerpa::gpio::Controller gpio_;
};
