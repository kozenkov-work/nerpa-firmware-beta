#include "Controller.h"

#include "hosts/esp32/boards/Board.h"
#include "hosts/shared/host.h"

namespace nerpa::gpio {
namespace {
bool writable(gpio_num_t pin) {
    return pin != GPIO_NUM_NC && GPIO_IS_VALID_OUTPUT_GPIO(pin) && !board::isButton(pin);
}
} // namespace

Controller::~Controller() {
    for (int i = 0; i < GPIO_NUM_MAX; ++i) {
        if (functions_[i] == Function::Unused) continue;
        const auto pin = static_cast<gpio_num_t>(i);
        configure(pin, board::isButton(pin) ? Mode::PullUp : Mode::Input);
    }
}

esp_err_t Controller::configure(gpio_num_t pin, Mode mode) {
    // Restore the digital mux after ADC use. Setting the output direction
    // also reconnects the GPIO latch in place of any previous LEDC signal.
    if (functions_[pin] == Function::Analog || functions_[pin] == Function::Unused) {
        const auto result = gpio_reset_pin(pin);
        if (result != ESP_OK) return result;
    }
    if (GPIO_IS_VALID_OUTPUT_GPIO(pin)) {
        const auto pull = mode == Mode::PullUp ? GPIO_PULLUP_ONLY :
                          mode == Mode::PullDown ? GPIO_PULLDOWN_ONLY : GPIO_FLOATING;
        const auto result = gpio_set_pull_mode(pin, pull);
        if (result != ESP_OK) return result;
    }
    const auto direction = mode == Mode::Output ? GPIO_MODE_INPUT_OUTPUT : GPIO_MODE_INPUT;
    const auto result = gpio_set_direction(pin, direction);
    if (result != ESP_OK) return result;
    if (functions_[pin] == Function::Pwm) pwm_.release(pin);
    functions_[pin] = mode == Mode::Output ? Function::Output : Function::Input;
    return ESP_OK;
}

int Controller::pinMode(int number, int code) {
    const auto pin = board::userPin(number);
    if (pin == GPIO_NUM_NC || code < 0 || code > 3) return ESP_ERR_INVALID_ARG;
    const auto mode = static_cast<Mode>(code);
    if (board::isButton(pin) && mode != Mode::PullUp) return ESP_ERR_INVALID_ARG;
    if (mode != Mode::Input && !GPIO_IS_VALID_OUTPUT_GPIO(pin)) return ESP_ERR_INVALID_ARG;
    return configure(pin, mode);
}

int Controller::digitalWrite(int number, int value) {
    const auto pin = board::userPin(number);
    if (!writable(pin)) return ESP_ERR_INVALID_ARG;
    const auto result = gpio_set_level(pin, value != 0);
    if (result != ESP_OK || functions_[pin] == Function::Output) return result;
    return configure(pin, Mode::Output);
}

int Controller::digitalRead(int number) {
    const auto pin = board::userPin(number);
    if (pin == GPIO_NUM_NC) return -1;
    if (functions_[pin] != Function::Input && functions_[pin] != Function::Output) {
        if (configure(pin, board::isButton(pin) ? Mode::PullUp : Mode::Input) != ESP_OK) return -1;
    }
    return gpio_get_level(pin);
}

int Controller::analogWrite(int number, int value) {
    const auto pin = board::userPin(number);
    if (!writable(pin) || !Host::validAnalog(value)) return ESP_ERR_INVALID_ARG;
    if (value == 0 || value == Host::AnalogMax) return digitalWrite(number, value != 0);

    const auto target = pwm_.select(pin, value);
    if (functions_[pin] != Function::Pwm && functions_[pin] != Function::Output) {
        const auto result = configure(pin, Mode::Output);
        if (result != ESP_OK) return result;
    }
    const auto result = pwm_.write(target);
    if (result == ESP_OK) functions_[pin] = Function::Pwm;
    return result;
}

int Controller::analogRead(int number) {
    const auto pin = board::userPin(number);
    if (pin == GPIO_NUM_NC || board::isButton(pin)) return -1;
    if (functions_[pin] != Function::Analog && configure(pin, Mode::Input) != ESP_OK) return -1;
    const int value = adc_.read(pin, functions_[pin] != Function::Analog);
    if (value >= 0) functions_[pin] = Function::Analog;
    return value;
}

} // namespace nerpa::gpio
