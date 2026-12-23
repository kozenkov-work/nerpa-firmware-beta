#include "instructions/handlers/host/host.h"

namespace instructions::host {

void i2cBeginTransmission(DataStack& data, Host& host) {
    host.i2cBeginTransmission(data.pop().get<Int>());
}

void i2cWrite(DataStack& data, Host& host) {
    const auto value = data.pop();
    host.i2cWrite(bytes(value));
}

void i2cEndTransmission(DataStack&, Host& host) {
    host.i2cEndTransmission();
}

void i2cRequest(DataStack& data, Host& host) {
    const auto quantity = data.pop().get<Int>();
    const auto address = data.pop().get<Int>();
    host.i2cRequest(address, quantity);
}

void i2cReadAvailable(DataStack& data, Host& host) {
    const auto text = host.i2cReadAvailable();
    data.push(Value::fromString({text.data(), text.size()}));
}

} // namespace instructions::host
