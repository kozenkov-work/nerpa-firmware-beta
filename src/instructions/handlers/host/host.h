#pragma once

#include "instructions/handlers/host/function.h"
#include "hosts/shared/host.h"
#include "stacks/data_stack.h"

#include <stdexcept>
#include <string_view>

namespace instructions::host {

void debugPrint(DataStack& data, Host& host);

void pinMode(DataStack& data, Host& host);
void digitalWrite(DataStack& data, Host& host);
void digitalRead(DataStack& data, Host& host);
void analogWrite(DataStack& data, Host& host);
void analogRead(DataStack& data, Host& host);

void timeDelay(DataStack& data, Host& host);
void timeMillis(DataStack& data, Host& host);

void i2cBeginTransmission(DataStack& data, Host& host);
void i2cWrite(DataStack& data, Host& host);
void i2cEndTransmission(DataStack& data, Host& host);
void i2cRequest(DataStack& data, Host& host);
void i2cReadAvailable(DataStack& data, Host& host);

inline void checkStatus(int status, const char* message) {
    if (status != 0) throw std::runtime_error(message);
}

inline std::string_view bytes(const Value& value) {
    const auto text = value.get<Str>();
    return text.len ? std::string_view{text.data, text.len} : std::string_view{};
}

} // namespace instructions::host
