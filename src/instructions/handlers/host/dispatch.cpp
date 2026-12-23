#include "instructions/instructions.h"
#include "instructions/handlers/host/host.h"

namespace instructions {

void invokeHost(DataStack& data, Host& h, HostOperand operand) {
    using host::Function;
    switch (static_cast<Function>(operand.id)) {
        case Function::DebugPrint: return host::debugPrint(data, h);
        case Function::PinMode: return host::pinMode(data, h);
        case Function::DigitalWrite: return host::digitalWrite(data, h);
        case Function::DigitalRead: return host::digitalRead(data, h);
        case Function::AnalogWrite: return host::analogWrite(data, h);
        case Function::AnalogRead: return host::analogRead(data, h);
        case Function::TimeDelay: return host::timeDelay(data, h);
        case Function::TimeMillis: return host::timeMillis(data, h);
        case Function::I2cBeginTransmission: return host::i2cBeginTransmission(data, h);
        case Function::I2cWrite: return host::i2cWrite(data, h);
        case Function::I2cEndTransmission: return host::i2cEndTransmission(data, h);
        case Function::I2cRequest: return host::i2cRequest(data, h);
        case Function::I2cReadAvailable: return host::i2cReadAvailable(data, h);
    }
    throw std::runtime_error("HOST: unknown function ID");
}

} // namespace instructions
