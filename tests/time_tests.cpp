#include "hosts/desktop/desktop_host.h"
#include "instructions/instructions.h"

#include <limits>
#include <stdexcept>

namespace {
class TestHost final : public DesktopHost {
public:
    std::int64_t nowUs = 123456789;
    std::int64_t monotonicUs() const override { return nowUs; }
};

void require(bool condition) {
    if (!condition) throw std::logic_error("Unexpected timer state");
}
}

int main() {
    TestHost host;
    DataStack stack;
    auto delay = [&](Int ms) {
        stack.push(Value{ms});
        instructions::invokeHost(stack, host, {0x06});
        require(stack.empty());
    };
    auto millis = [&] {
        instructions::invokeHost(stack, host, {0x07});
        return stack.pop().get<Int>();
    };

    host.startProgram();
    delay(0);
    require(!host.isWaiting());
    host.nowUs += 999;
    require(millis() == 0);
    delay(1);
    host.nowUs += 999;
    require(millis() == 1 && host.remainingDelayUs() == 1);
    ++host.nowUs;
    require(!host.isWaiting());

    constexpr auto max = std::numeric_limits<Int>::max();
    delay(max);
    require(host.remainingDelayUs() == max * 1000LL);
    host.startProgram();
    require(!host.isWaiting() && millis() == 0);

    try {
        delay(-1);
        throw std::logic_error("Negative delay accepted");
    } catch (const std::runtime_error&) {}
    require(!host.isWaiting());

    host.nowUs += max * 1000LL;
    require(millis() == max);
    delay(2);
    host.nowUs += 1000;
    require(millis() == 0 && host.isWaiting());
    host.nowUs += 1000;
    require(millis() == 1 && !host.isWaiting());

    host.nowUs += (max + 1LL) * 1000;
    require(millis() == 1);
}
