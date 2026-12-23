#pragma once

#include "Channels.h"
#include "driver/ledc.h"
#include "driver/gpio.h"

namespace nerpa::gpio {

class Pwm {
public:
    struct Target {
        gpio_num_t pin;
        int duty;
        int index;
    };

    // Check capacity before changing the GPIO direction.
    Target select(gpio_num_t pin, int duty) const {
        return {pin, duty, channels_.select(pin, duty)};
    }
    esp_err_t write(Target target);
    void release(gpio_num_t pin);

private:
#if SOC_LEDC_SUPPORT_HS_MODE
    static constexpr int Groups = 2;
#else
    static constexpr int Groups = 1;
#endif
    Channels<Groups * LEDC_CHANNEL_MAX> channels_;
    bool configured_[LEDC_SPEED_MODE_MAX]{};

    esp_err_t configureTimer(ledc_mode_t mode);
    static void stop(int index);
};

} // namespace nerpa::gpio
