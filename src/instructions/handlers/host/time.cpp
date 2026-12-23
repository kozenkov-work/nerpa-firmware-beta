#include "instructions/handlers/host/host.h"

#include <limits>

namespace instructions::host {

void timeDelay(DataStack& data, Host& host) {
    const auto timeout = data.pop().get<Int>();
    if (timeout < 0) throw std::runtime_error("time_delay: negative timeout");
    checkStatus(host.timeDelay(timeout), "time_delay: host operation failed");
}

void timeMillis(DataStack& data, Host& host) {
    constexpr auto periodMs = std::numeric_limits<Int>::max() + 1LL;
    const auto elapsed = host.timeMillis();
    if (elapsed < 0) throw std::runtime_error("time_millis: negative elapsed time");
    data.push(Value{static_cast<Int>(elapsed % periodMs)});
}

} // namespace instructions::host
