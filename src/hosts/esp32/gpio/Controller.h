#pragma once

#include "Adc.h"
#include "Pwm.h"

namespace nerpa::gpio {

class Controller {
public:
    Controller() = default;
    Controller(const Controller&) = delete;
    Controller& operator=(const Controller&) = delete;
    ~Controller();

    int pinMode(int pin, int mode);
    int digitalWrite(int pin, int value);
    int digitalRead(int pin);
    int analogWrite(int pin, int value);
    int analogRead(int pin);

private:
    enum class Mode { Input = 0, Output = 1, PullUp = 2, PullDown = 3 };
    enum class Function : uint8_t { Unused, Input, Output, Analog, Pwm };
    Function functions_[GPIO_NUM_MAX]{};
    Pwm pwm_;
    Adc adc_;

    esp_err_t configure(gpio_num_t pin, Mode mode);
};

} // namespace nerpa::gpio
