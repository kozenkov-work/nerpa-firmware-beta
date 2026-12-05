#include "instructions/handlers/math/math.h"

namespace instructions::math {

Value runBool(DataStack& stack, Operation operation) {
    switch (operation) {
        case Operation::Or:
            return binary<Bool>(stack, [](Bool a, Bool b) { return a || b; });
        case Operation::And:
            return binary<Bool>(stack, [](Bool a, Bool b) { return a && b; });
        case Operation::Not:
            return unary<Bool>(stack, [](Bool a) { return !a; });
        case Operation::ToInt:
            return unary<Bool>(stack, [](Bool a) { return static_cast<Int>(a); });
        case Operation::ToFloat:
            return unary<Bool>(stack, [](Bool a) { return static_cast<Float>(a); });
        case Operation::ToStr:
            return unary<Bool>(stack, [](Bool a) {
                return Value::fromString(a ? Str{"true", 4} : Str{"false", 5});
            });
        default:
            throw std::runtime_error("MATH: unsupported bool operation");
    }
}

} // namespace instructions::math
