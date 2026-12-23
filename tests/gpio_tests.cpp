#include "hosts/desktop/desktop_host.h"
#include "hosts/esp32/gpio/Channels.h"
#include "instructions/instructions.h"

#include <stdexcept>
#include <string>

namespace {
void require(bool condition) {
    if (!condition) throw std::logic_error("GPIO test failed");
}

template<class Action>
void rejects(Action action) {
    try {
        action();
    } catch (const std::runtime_error&) {
        return;
    }
    throw std::logic_error("Missing GPIO error");
}

template<int Capacity>
void testChannels() {
    nerpa::gpio::Channels<Capacity> pool;
    auto write = [&](int pin, int duty) {
        const int channel = pool.select(pin, duty);
        pool.attach(channel, pin, duty);
        return channel;
    };

    for (int i = 0; i < Capacity; ++i) require(write(i, i + 1) == i);
    require(write(33, 1) == 0);
    require(write(33, 1) == 0);
    rejects([&] { write(33, 500); });
    rejects([&] { write(32, 500); });
    require(pool.owns(0, 0) && pool.owns(0, 33) && pool.duty(0) == 1);
    require(write(1, 200) == 1); // Exclusive channel can change even at capacity.
    require(write(1, 1) == 0);
    require(!pool.active(1));
    require(write(33, 500) == 1);
    require(pool.duty(0) == 1 && pool.owns(0, 0) && !pool.owns(0, 33));
    require(pool.release(0) == -1);
    require(pool.release(1) == 0);
    require(write(32, 600) == 0);
}

class TestHost : public DesktopHost {
public:
    int analogWrite(int pin, int value) override {
        require(pin == 3);
        written = value;
        return 0;
    }
    int analogRead(int pin) override {
        require(pin == 3);
        return sample;
    }
    int written = -1;
    int sample = 0;
};

void testAnalog() {
    TestHost host;
    DataStack stack;
    auto read = [&] {
        stack.push(Value{Int{3}});
        instructions::invokeHost(stack, host, {0x05});
    };
    auto write = [&](Value value) {
        stack.push(Value{Int{3}});
        stack.push(value);
        instructions::invokeHost(stack, host, {0x04});
    };
    for (int value : {0, 1, 2048, 4094, 4095}) {
        host.sample = value;
        read();
        require(stack.size() == 1);
        write(stack.pop());
        require(host.written == value && stack.empty());
    }
    for (int value : {-1, 4096}) {
        host.sample = value;
        rejects(read);
        rejects([&] { write(Value{Int{value}}); });
    }
    rejects([&] { write(Value{Float{0.5}}); });
    require(host.written == 4095);
}
} // namespace

int main() {
    testChannels<8>();
    testChannels<16>();
    testAnalog();
}
