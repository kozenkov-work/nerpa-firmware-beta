#include "instructions/handlers/math/math.h"

#include <limits>

namespace instructions::math {
namespace {

Int checked(std::int64_t value) {
    if (value < std::numeric_limits<Int>::min() || value > std::numeric_limits<Int>::max()) {
        throw std::overflow_error("MATH: int overflow");
    }
    return static_cast<Int>(value);
}

} // namespace

Value runInt(DataStack& stack, Operation operation) {
    switch (operation) {
        case Operation::Add:
            return binary<Int>(stack, [](std::int64_t a, Int b) { return checked(a + b); });
        case Operation::Subtract:
            return binary<Int>(stack, [](std::int64_t a, Int b) { return checked(a - b); });
        case Operation::Multiply:
            return binary<Int>(stack, [](std::int64_t a, Int b) { return checked(a * b); });
        case Operation::Divide:
            return binary<Int>(stack, [](std::int64_t a, Int b) {
                if (b == 0) throw std::runtime_error("MATH: division by zero");
                return checked(a / b);
            });
        case Operation::Negate:
            return unary<Int>(stack, [](std::int64_t a) { return checked(-a); });
        case Operation::Remainder:
            return binary<Int>(stack, [](std::int64_t a, Int b) {
                if (b == 0) throw std::runtime_error("MATH: remainder by zero");
                return static_cast<Int>(a % b);
            });
        case Operation::ToFloat:
            return unary<Int>(stack, [](Int a) { return static_cast<Float>(a); });
        case Operation::ToBool:
            return unary<Int>(stack, [](Int a) { return a != 0; });
        case Operation::ToStr:
            return unary<Int>(stack, formatNumber<Int>);
        default:
            throw std::runtime_error("MATH: unsupported int operation");
    }
}

} // namespace instructions::math
