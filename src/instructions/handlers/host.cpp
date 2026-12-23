#include "instructions/instructions.h"

#include "hosts/shared/host.h"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace instructions {
namespace {

void checkStatus(int status, const char* message) {
    if (status != 0) throw std::runtime_error(message);
}

std::string_view bytes(const Value& value) {
    const auto text = value.get<Str>();
    return text.len ? std::string_view{text.data, text.len} : std::string_view{};
}

} // namespace

void invokeHost(DataStack& data, Host& host, HostOperand operand) {
    switch (static_cast<HostFunction>(operand.id)) {
        case HostFunction::DebugPrint: {
            const auto value = data.pop();
            host.debugPrint(std::string(bytes(value)));
            return;
        }
        case HostFunction::PinMode: {
            const auto mode = data.pop().get<Int>();
            const auto pin = data.pop().get<Int>();
            checkStatus(host.pinMode(pin, mode), "pin_mode: host operation failed");
            return;
        }
        case HostFunction::DigitalWrite: {
            const auto state = data.pop().get<Bool>();
            const auto pin = data.pop().get<Int>();
            checkStatus(host.digitalWrite(pin, state), "digital_write: host operation failed");
            return;
        }
        case HostFunction::DigitalRead: {
            const auto state = host.digitalRead(data.pop().get<Int>());
            if (state < 0) throw std::runtime_error("digital_read: host operation failed");
            data.push(Value{state != 0});
            return;
        }
        case HostFunction::AnalogWrite: {
            const auto value = data.pop();
            if (value.type() != ValueType::Int) {
                throw std::runtime_error("analog_write: expected int in 0–4095");
            }
            const auto state = value.get<Int>();
            const auto pin = data.pop().get<Int>();
            if (!Host::validAnalog(state)) throw std::runtime_error("analog_write: state outside 0–4095");
            checkStatus(host.analogWrite(pin, state), "analog_write: host operation failed");
            return;
        }
        case HostFunction::AnalogRead: {
            const auto state = host.analogRead(data.pop().get<Int>());
            if (!Host::validAnalog(state)) throw std::runtime_error("analog_read: invalid host result");
            data.push(Value{static_cast<Int>(state)});
            return;
        }
        case HostFunction::TimeDelay: {
            const auto timeout = data.pop().get<Int>();
            if (timeout < 0) throw std::runtime_error("time_delay: negative timeout");
            checkStatus(host.timeDelay(timeout), "time_delay: host operation failed");
            return;
        }
        case HostFunction::TimeMillis: {
            const auto elapsed = std::trunc(host.timeMillis());
            if (!(elapsed >= 0 && elapsed <= std::numeric_limits<Int>::max())) {
                throw std::runtime_error("time_millis: value outside int range");
            }
            data.push(Value{static_cast<Int>(elapsed)});
            return;
        }
        case HostFunction::I2cBeginTransmission:
            host.i2cBeginTransmission(data.pop().get<Int>());
            return;
        case HostFunction::I2cWrite: {
            const auto value = data.pop();
            host.i2cWrite(bytes(value));
            return;
        }
        case HostFunction::I2cEndTransmission:
            host.i2cEndTransmission();
            return;
        case HostFunction::I2cRequest: {
            const auto quantity = data.pop().get<Int>();
            const auto address = data.pop().get<Int>();
            host.i2cRequest(address, quantity);
            return;
        }
        case HostFunction::I2cReadAvailable: {
            const auto text = host.i2cReadAvailable();
            data.push(Value::fromString({text.data(), text.size()}));
            return;
        }
    }
    throw std::runtime_error("HOST: unknown function ID");
}

} // namespace instructions
