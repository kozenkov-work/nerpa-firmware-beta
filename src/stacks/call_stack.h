#pragma once

#include "stacks/fixed_stack.hpp"

#include <cstddef>
#include <cstdint>

struct CallFrame {
    std::uint64_t returnIp = 0;
    std::size_t stackBase = 0;
    bool entryFunction = false;
};

using CallStack = FixedStack<CallFrame, 32>;
