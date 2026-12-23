#pragma once

#include <cstdint>
#include <stdexcept>

namespace nerpa::gpio {

// A bit identifies a physical GPIO. Selection never mutates an active signal.
template<int Count>
class Channels {
public:
    static constexpr int None = -1;

    int select(int pin, int duty) const {
        int free = None;
        int exclusive = None;
        for (int i = 0; i < Count; ++i) {
            const auto& channel = channels_[i];
            if (channel.pins && channel.duty == duty) return i;
            if (channel.pins == bit(pin)) exclusive = i;
            if (!channel.pins && free == None) free = i;
        }
        if (exclusive != None) return exclusive;
        if (free != None) return free;
        throw std::runtime_error("analog_write: PWM channel limit reached");
    }

    bool active(int index) const { return channels_[index].pins != 0; }
    bool owns(int index, int pin) const { return channels_[index].pins & bit(pin); }
    int duty(int index) const { return channels_[index].duty; }

    // Returns a channel that can now be stopped.
    int release(int pin) {
        for (int i = 0; i < Count; ++i) {
            if (!owns(i, pin)) continue;
            channels_[i].pins &= ~bit(pin);
            return active(i) ? None : i;
        }
        return None;
    }

    int attach(int index, int pin, int duty) {
        const int unused = owns(index, pin) ? None : release(pin);
        channels_[index].pins |= bit(pin);
        channels_[index].duty = duty;
        return unused;
    }

private:
    static constexpr uint64_t bit(int pin) { return uint64_t{1} << pin; }

    struct Channel {
        uint64_t pins;
        int duty;
    };
    Channel channels_[Count]{};
};

} // namespace nerpa::gpio
