#include "instructions/instructions.h"
#include "instructions/handlers/math/math.h"

namespace instructions {

void calculate(DataStack& stack, MathOperand operand) {
    const auto type = static_cast<ValueType>(operand.id >> 8);
    const auto operation = static_cast<math::Operation>(operand.id & 0xFF);

    if (operation == math::Operation::ToNone &&
        (type == ValueType::Int || type == ValueType::Float ||
         type == ValueType::Bool || type == ValueType::Str)) {
        if (stack.pop().type() != type) {
            throw std::runtime_error("MATH: operand type mismatch");
        }
        stack.push(Value{});
        return;
    }

    switch (type) {
        case ValueType::Int: stack.push(math::runInt(stack, operation)); return;
        case ValueType::Float: stack.push(math::runFloat(stack, operation)); return;
        case ValueType::Bool: stack.push(math::runBool(stack, operation)); return;
        case ValueType::Str: stack.push(math::runStr(stack, operation)); return;
        default: throw std::runtime_error("MATH: unsupported operand type");
    }
}

} // namespace instructions
