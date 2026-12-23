#include "Adc.h"

namespace nerpa::gpio {

Adc::~Adc() {
    for (auto handle : units_) {
        if (handle) adc_oneshot_del_unit(handle);
    }
}

int Adc::read(gpio_num_t pin, bool configure) {
    auto& input = inputs_[pin];
    if (configure) {
        if (adc_oneshot_io_to_channel(pin, &input.unit, &input.channel) != ESP_OK) return -1;
        auto& handle = units_[input.unit];
        if (!handle) {
            adc_oneshot_unit_init_cfg_t config{};
            config.unit_id = input.unit;
            if (adc_oneshot_new_unit(&config, &handle) != ESP_OK) return -1;
        }
        // Switching back from digital I/O also requires restoring analog routing.
        adc_oneshot_chan_cfg_t config{};
        config.atten = ADC_ATTEN_DB_12;
        config.bitwidth = ADC_BITWIDTH_12;
        if (adc_oneshot_config_channel(handle, input.channel, &config) != ESP_OK) return -1;
    }

    int raw = 0;
    if (adc_oneshot_read(units_[input.unit], input.channel, &raw) != ESP_OK) return -1;
    return raw;
}

} // namespace nerpa::gpio
