#pragma once

#include <cstdint>
#include <string>

#include "hosts/esp32/gpio/Controller.h"
#include "hosts/shared/host.h"

class Esp32Host final : public Host {
public:
    using ConsolePrinter = void (*)(void* context, const std::string& text);

    Esp32Host(void* context, ConsolePrinter consolePrinter);

    void debugPrint(const std::string& text) override;
    int pinMode(int pin, int mode) override;
    int digitalWrite(int pin, int value) override;
    int digitalRead(int pin) override;
    int analogWrite(int pin, int value) override;
    int analogRead(int pin) override;

private:
    std::int64_t monotonicUs() const override;

    void* context_;
    ConsolePrinter consolePrinter_;

    nerpa::gpio::Controller gpio_;
};
