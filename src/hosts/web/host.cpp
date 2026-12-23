#include "web_host.h"

#include <emscripten.h>

#include <cmath>
#include <utility>

WebHost::WebHost(Print print, ReadPin readPin)
    : print_(std::move(print)), readPin_(std::move(readPin)) {}

void WebHost::debugPrint(const std::string& text) {
    if (print_) print_(text);
}

int WebHost::pinMode(int pin, int mode) {
    if (pin < 0 || mode < 0 || mode > 3) return -1;
    pins_[pin].mode = mode;
    debugPrint("GPIO " + std::to_string(pin) + " настроен, режим " + std::to_string(mode));
    return 0;
}

int WebHost::digitalWrite(int pin, int value) {
    if (pin < 0) return -1;
    const int level = value != 0;
    pins_[pin].digital = level;
    debugPrint("Цифровая запись в GPIO " + std::to_string(pin) + " → " + std::to_string(level));
    return 0;
}

int WebHost::digitalRead(int pin) {
    if (pin < 0) return -1;
    const auto found = pins_.find(pin);
    const int current = found == pins_.end() ? 0 : found->second.digital;
    const int value = readPin_(pin, false, current) != 0.0;
    debugPrint("Цифровое чтение GPIO " + std::to_string(pin) + " → " + std::to_string(value));
    return value;
}

int WebHost::analogWrite(int pin, int value) {
    if (pin < 0 || !validAnalog(value)) return -1;
    pins_[pin].analog = value;
    debugPrint("Аналоговая запись в GPIO " + std::to_string(pin) + " → " + std::to_string(value));
    return 0;
}

int WebHost::analogRead(int pin) {
    if (pin < 0) return -1;
    const auto found = pins_.find(pin);
    const double current = found == pins_.end() ? 0.0 : found->second.analog;
    const double value = readPin_(pin, true, current);
    if (!(value >= 0 && value <= AnalogMax && std::trunc(value) == value)) return -1;
    debugPrint("Аналоговое чтение GPIO " + std::to_string(pin) + " → " + std::to_string(value));
    return value;
}

std::int64_t WebHost::monotonicUs() const {
    return static_cast<std::int64_t>(emscripten_get_now() * 1000.0);
}
