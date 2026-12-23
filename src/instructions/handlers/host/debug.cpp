#include "instructions/handlers/host/host.h"

namespace instructions::host {

void debugPrint(DataStack& data, Host& host) {
    const auto value = data.pop();
    host.debugPrint(std::string(bytes(value)));
}

} // namespace instructions::host
