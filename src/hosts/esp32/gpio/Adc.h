#pragma once

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

namespace nerpa::gpio {

class Adc {
public:
    ~Adc();
    int read(gpio_num_t pin, bool configure);

private:
    struct Input {
        adc_unit_t unit;
        adc_channel_t channel;
    };
    Input inputs_[GPIO_NUM_MAX]{};
    adc_oneshot_unit_handle_t units_[2]{};
};

} // namespace nerpa::gpio
