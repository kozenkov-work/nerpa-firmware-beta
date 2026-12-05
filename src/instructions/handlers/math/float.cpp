#include "instructions/handlers/math/math.h"

#include <cmath>
#include <limits>

namespace instructions::math {

Value runFloat(DataStack& stack, Operation operation) {
    switch (operation) {
        case Operation::Add:
            return binary<Float>(stack, [](Float a, Float b) { return a + b; });
        case Operation::Subtract:
            return binary<Float>(stack, [](Float a, Float b) { return a - b; });
        case Operation::Multiply:
            return binary<Float>(stack, [](Float a, Float b) { return a * b; });
        case Operation::Divide:
            return binary<Float>(stack, [](Float a, Float b) {
                if (b == 0.0f) throw std::runtime_error("MATH: division by zero");
                return a / b;
            });
        case Operation::Negate:
            return unary<Float>(stack, [](Float a) { return -a; });
        case Operation::Remainder:
            return binary<Float>(stack, [](Float a, Float b) {
                if (b == 0.0f) throw std::runtime_error("MATH: remainder by zero");
                return std::fmod(a, b);
            });
        case Operation::ToInt:
            return unary<Float>(stack, [](Float a) {
                const double truncated = std::trunc(static_cast<double>(a));
                if (!(truncated >= std::numeric_limits<Int>::min() &&
                      truncated <= std::numeric_limits<Int>::max())) {
                    throw std::runtime_error("MATH: float outside int range");
                }
                return static_cast<Int>(truncated);
            });
        case Operation::ToBool:
            return unary<Float>(stack, [](Float a) {
                if (!std::isfinite(a)) throw std::runtime_error("MATH: float must be finite");
                return a != 0.0f;
            });
        case Operation::ToStr:
            return unary<Float>(stack, [](Float a) {
                if (!std::isfinite(a)) throw std::runtime_error("MATH: float must be finite");
                return formatNumber(a);
            });
        default:
            throw std::runtime_error("MATH: unsupported float operation");
    }
}

} // namespace instructions::math
