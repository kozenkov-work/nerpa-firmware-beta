#include "Esp32Host.h"

#include <cstdio>

#include "esp_timer.h"

Esp32Host::Esp32Host(void* context, ConsolePrinter consolePrinter)
    : context_(context), consolePrinter_(consolePrinter) {}

void Esp32Host::debugPrint(const std::string& text) {
    std::printf("%s\n", text.c_str());
    consolePrinter_(context_, text);
}

std::int64_t Esp32Host::monotonicUs() const {
    return esp_timer_get_time();
}

int Esp32Host::pinMode(int pin, int mode) {
    return gpio_.pinMode(pin, mode);
}

int Esp32Host::digitalWrite(int pin, int value) {
    return gpio_.digitalWrite(pin, value);
}

int Esp32Host::digitalRead(int pin) {
    return gpio_.digitalRead(pin);
}

int Esp32Host::analogWrite(int pin, int value) {
    return gpio_.analogWrite(pin, value);
}

int Esp32Host::analogRead(int pin) {
    return gpio_.analogRead(pin);
}
