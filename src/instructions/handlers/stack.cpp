#include "instructions/instructions.h"

#include <type_traits>
#include <utility>

namespace instructions {

void pushConst(DataStack& stack, const ConstOperand& operand) {
    stack.push(std::visit([](auto value) -> Value {
        using T = decltype(value);
        if constexpr (std::is_same_v<T, Str>) {
            return Value::fromString(value);
        } else if constexpr (std::is_same_v<T, ArrayType>) {
            return Value::emptyArray(value);
        } else if constexpr (std::is_same_v<T, std::monostate>) {
            return Value{};
        } else {
            return Value{value};
        }
    }, operand));
}

void pop(DataStack& stack) {
    stack.pop();
}

void dup(DataStack& stack) {
    Value value = stack.pop();
    stack.push(value);
    stack.push(std::move(value));
}

} // namespace instructions
