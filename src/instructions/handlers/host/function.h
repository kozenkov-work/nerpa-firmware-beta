#pragma once

#include <cstdint>

namespace instructions::host {

enum class Function : std::uint16_t {
    DebugPrint = 0x00,
    PinMode = 0x01,
    DigitalWrite = 0x02,
    DigitalRead = 0x03,
    AnalogWrite = 0x04,
    AnalogRead = 0x05,
    TimeDelay = 0x06,
    TimeMillis = 0x07,
    I2cBeginTransmission = 0x08,
    I2cWrite = 0x09,
    I2cEndTransmission = 0x0A,
    I2cRequest = 0x0B,
    I2cReadAvailable = 0x0C,
};

} // namespace instructions::host
