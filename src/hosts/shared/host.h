#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

enum class HostFunction : std::int32_t {
    DebugPrint = 0,
    PinMode = 1,
    DigitalWrite = 2,
    DigitalRead = 3,
    AnalogWrite = 4,
    AnalogRead = 5,
    TimeDelay = 6,
    TimeMillis = 7,
    I2cBeginTransmission = 0x08,
    I2cWrite = 0x09,
    I2cEndTransmission = 0x0A,
    I2cRequest = 0x0B,
    I2cReadAvailable = 0x0C,
};

template<typename Analog>
class BasicHost {

public:

    virtual ~BasicHost() = default;
    virtual void startProgram() {}
    virtual void debugPrint(const std::string& text) = 0;
    virtual int pinMode(int pin, int mode) = 0;
    virtual int digitalWrite(int pin, int value) = 0;
    virtual int digitalRead(int pin) = 0;
    virtual int analogWrite(int pin, Analog value) = 0;
    virtual Analog analogRead(int pin) = 0;
    virtual int timeDelay(double milliseconds) = 0;
    virtual double timeMillis() = 0;
    virtual void i2cBeginTransmission(int) { throw std::runtime_error("I2C unavailable on this host"); }
    virtual void i2cWrite(std::string_view) { throw std::runtime_error("I2C unavailable on this host"); }
    virtual void i2cEndTransmission() { throw std::runtime_error("I2C unavailable on this host"); }
    virtual void i2cRequest(int, int) { throw std::runtime_error("I2C unavailable on this host"); }
    virtual std::string i2cReadAvailable() { throw std::runtime_error("I2C unavailable on this host"); }
    virtual bool shouldStop() { return false; }

};

class Host : public BasicHost<int> {
public:
    static constexpr int AnalogMax = 4095;
    static constexpr bool validAnalog(int value) {
        return value >= 0 && value <= AnalogMax;
    }
};
