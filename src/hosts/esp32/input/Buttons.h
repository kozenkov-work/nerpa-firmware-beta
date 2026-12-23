#pragma once

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"

class Buttons {
public:
    struct Events {
        bool up = false;
        bool down = false;
        bool select = false;
        bool back = false;
        bool reset = false;

        bool any() const { return up || down || select || back || reset; }
    };

    bool begin();
    Events read();
    bool readReset();

private:
    struct ButtonState {
        gpio_num_t pin;
        bool stableState = true;
        bool lastReading = true;
        TickType_t readingChangedAt = 0;
    };

    static constexpr gpio_num_t RESET_PIN = GPIO_NUM_15;

    bool update(ButtonState& button);
    static void IRAM_ATTR resetIsr(void* context);

    ButtonState up_{GPIO_NUM_17};
    ButtonState down_{GPIO_NUM_16};
    ButtonState select_{GPIO_NUM_13};
    ButtonState back_{GPIO_NUM_4};

    volatile bool resetInterruptPending_ = false;
    TickType_t lastResetHandledAt_ = 0;
};
