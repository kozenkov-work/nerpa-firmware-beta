#pragma once

#include "stacks/data_stack.h"

#include <charconv>
#include <cstdint>
#include <stdexcept>

namespace instructions::math {

enum class Operation : std::uint8_t {
    Add = 0x00,
    Subtract = 0x01,
    Multiply = 0x02,
    Divide = 0x03,
    Negate = 0x04,
    Or = 0x05,
    And = 0x06,
    Not = 0x07,
    Remainder = 0x08,
    ToInt = 0x09,
    ToFloat = 0x0A,
    ToBool = 0x0B,
    ToStr = 0x0C,
    ToNone = 0x0D,
    ArrayGet = 0x0E,
    ArraySet = 0x0F,
    ArrayAppend = 0x10,
    ArrayLen = 0x11,
};

Value runInt(DataStack& stack, Operation operation);
Value runFloat(DataStack& stack, Operation operation);
Value runBool(DataStack& stack, Operation operation);
Value runStr(DataStack& stack, Operation operation);

template <class T, class Function>
Value unary(DataStack& stack, Function function) {
    const auto value = stack.pop();
    return Value{function(value.get<T>())};
}

template <class T, class Function>
Value binary(DataStack& stack, Function function) {
    const auto b = stack.pop();
    const auto a = stack.pop();
    return Value{function(a.get<T>(), b.get<T>())};
}

template <class T>
Value formatNumber(T value) {
    char buffer[64];
    const auto [end, error] = std::to_chars(buffer, buffer + sizeof(buffer), value);
    if (error != std::errc{}) throw std::runtime_error("MATH: cannot format number");
    return Value::fromString({buffer, static_cast<std::size_t>(end - buffer)});
}

} // namespace instructions::math
