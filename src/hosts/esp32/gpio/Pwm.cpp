#include "Pwm.h"

#include "esp_rom_gpio.h"
#include "hal/ledc_periph.h"

namespace nerpa::gpio {
namespace {
constexpr auto Timer = LEDC_TIMER_0;

ledc_mode_t group(int index) {
#if SOC_LEDC_SUPPORT_HS_MODE
    if (index >= LEDC_CHANNEL_MAX) return LEDC_HIGH_SPEED_MODE;
#endif
    return LEDC_LOW_SPEED_MODE;
}

ledc_channel_t channel(int index) {
    return static_cast<ledc_channel_t>(index % LEDC_CHANNEL_MAX);
}
} // namespace

esp_err_t Pwm::configureTimer(ledc_mode_t mode) {
    if (configured_[mode]) return ESP_OK;
    ledc_timer_config_t config{};
    config.speed_mode = mode;
    config.timer_num = Timer;
    config.duty_resolution = LEDC_TIMER_12_BIT;
    config.freq_hz = 5000;
    config.clk_cfg = LEDC_AUTO_CLK;
    const auto result = ledc_timer_config(&config);
    configured_[mode] = result == ESP_OK;
    return result;
}

esp_err_t Pwm::write(Target target) {
    const auto [pin, duty, index] = target;
    const auto mode = group(index);
    const auto id = channel(index);
    const bool attached = channels_.owns(index, pin);

    if (!channels_.active(index)) {
        auto result = configureTimer(mode);
        if (result != ESP_OK) return result;
        result = ledc_bind_channel_timer(mode, id, Timer);
        if (result != ESP_OK) return result;
    }

    if (!channels_.active(index) || channels_.duty(index) != duty) {
        auto result = ledc_set_duty_with_hpoint(mode, id, duty, 0);
        if (result != ESP_OK) return result;
        result = ledc_update_duty(mode, id);
        if (result != ESP_OK) return result;
    }

    if (!attached) {
        // IDF 6.1 ledc_set_pin reserves a pin until the whole channel is
        // deleted. Route via the matrix so a single shared output can move.
        const auto signal = ledc_periph_signal[0].speed_mode[mode].sig_out_idx[id];
        esp_rom_gpio_connect_out_signal(pin, signal, false, false);
    }
    stop(channels_.attach(index, pin, duty));
    return ESP_OK;
}

void Pwm::stop(int index) {
    if (index >= 0) ledc_stop(group(index), channel(index), 0);
}

void Pwm::release(gpio_num_t pin) {
    stop(channels_.release(pin));
}

} // namespace nerpa::gpio
