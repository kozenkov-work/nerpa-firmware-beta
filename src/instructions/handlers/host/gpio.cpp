#include "instructions/handlers/host/host.h"

namespace instructions::host {

void pinMode(DataStack& data, Host& host) {
    const auto mode = data.pop().get<Int>();
    const auto pin = data.pop().get<Int>();
    checkStatus(host.pinMode(pin, mode), "pin_mode: host operation failed");
}

void digitalWrite(DataStack& data, Host& host) {
    const auto state = data.pop().get<Bool>();
    const auto pin = data.pop().get<Int>();
    checkStatus(host.digitalWrite(pin, state), "digital_write: host operation failed");
}

void digitalRead(DataStack& data, Host& host) {
    const auto state = host.digitalRead(data.pop().get<Int>());
    if (state < 0) throw std::runtime_error("digital_read: host operation failed");
    data.push(Value{state != 0});
}

void analogWrite(DataStack& data, Host& host) {
    const auto value = data.pop();
    if (value.type() != ValueType::Int) {
        throw std::runtime_error("analog_write: expected int in 0–4095");
    }
    const auto state = value.get<Int>();
    const auto pin = data.pop().get<Int>();
    if (!Host::validAnalog(state)) throw std::runtime_error("analog_write: state outside 0–4095");
    checkStatus(host.analogWrite(pin, state), "analog_write: host operation failed");
}

void analogRead(DataStack& data, Host& host) {
    const auto state = host.analogRead(data.pop().get<Int>());
    if (!Host::validAnalog(state)) throw std::runtime_error("analog_read: invalid host result");
    data.push(Value{static_cast<Int>(state)});
}

} // namespace instructions::host
