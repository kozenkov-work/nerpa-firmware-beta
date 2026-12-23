#pragma once

#include "driver/gpio.h"
#include "sdkconfig.h"

namespace nerpa::board {

#if CONFIG_IDF_TARGET_ESP32S3
constexpr gpio_num_t sda = GPIO_NUM_18, scl = GPIO_NUM_17;
constexpr gpio_num_t sdCs = GPIO_NUM_14, mosi = GPIO_NUM_11, miso = GPIO_NUM_13, clk = GPIO_NUM_12;
constexpr gpio_num_t up = GPIO_NUM_38, down = GPIO_NUM_39, reset = GPIO_NUM_42;
constexpr gpio_num_t select = GPIO_NUM_41, back = GPIO_NUM_40; // Right / Left

// layout-v2, J5 contacts 4..16
inline gpio_num_t userPin(int pin) {
    constexpr gpio_num_t pins[] = {
        GPIO_NUM_1, GPIO_NUM_2, GPIO_NUM_4, GPIO_NUM_5, GPIO_NUM_6, GPIO_NUM_7,
        GPIO_NUM_8, GPIO_NUM_9, GPIO_NUM_10, GPIO_NUM_15, GPIO_NUM_16, GPIO_NUM_19, GPIO_NUM_20
    };
    return pin >= 1 && pin <= 13 ? pins[pin - 1] : GPIO_NUM_NC;
}
#elif CONFIG_IDF_TARGET_ESP32
constexpr gpio_num_t sda = GPIO_NUM_21, scl = GPIO_NUM_22;
constexpr gpio_num_t sdCs = GPIO_NUM_5, mosi = GPIO_NUM_23, miso = GPIO_NUM_19, clk = GPIO_NUM_18;
constexpr gpio_num_t up = GPIO_NUM_17, down = GPIO_NUM_16, reset = GPIO_NUM_15;
constexpr gpio_num_t select = GPIO_NUM_13, back = GPIO_NUM_4;

// Keep physical numbering on Classic. GPIO6..11 belong to flash.
inline gpio_num_t userPin(int pin) {
    if (pin < 0 || pin >= GPIO_NUM_MAX || !GPIO_IS_VALID_GPIO(pin)) return GPIO_NUM_NC;
    if ((pin >= 6 && pin <= 11) || pin == sda || pin == scl || pin == sdCs ||
        pin == mosi || pin == miso || pin == clk || pin == reset || pin == 1 || pin == 3)
        return GPIO_NUM_NC;
    return static_cast<gpio_num_t>(pin);
}
#else
#error Unsupported Nerpa board
#endif

constexpr bool isButton(gpio_num_t pin) {
    return pin == up || pin == down || pin == select || pin == back;
}

} // namespace nerpa::board
