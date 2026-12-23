#include "instructions/instructions.h"
#include "instructions/handlers/op/op.h"

#include <limits>

namespace instructions {
namespace {

void runArray(DataStack& stack, op::Operation operation) {
    using op::Operation;
    if (operation == Operation::ArrayLen) {
        const auto array = stack.pop();
        stack.push(Value{static_cast<Int>(array.get<Array>().len)});
        return;
    }
    auto value = operation == Operation::ArraySet ? stack.pop() : Value{};
    const auto arg = stack.pop().get<Int>();
    if (arg < 0) throw std::runtime_error("Negative array index or count");
    const auto n = static_cast<std::size_t>(arg);
    if (operation == Operation::ArrayAppend) {
        const auto args = stack.topRange(n + 1);
        auto array = args[0];
        if (n > std::numeric_limits<Int>::max() - array.get<Array>().len) {
            throw std::overflow_error("Array length exceeds int range");
        }
        array.append({args + 1, n});
        for (std::size_t i = 0; i <= n; ++i) stack.pop();
        return;
    }
    auto array = stack.pop();
    const auto items = array.get<Array>();
    if (n >= items.len) throw std::runtime_error("Array index out of bounds");
    switch (operation) {
        case Operation::ArrayGet: stack.push(items[n]); return;
        case Operation::ArraySet: array.setElement(n, std::move(value)); return;
        default: throw std::runtime_error("Unsupported array operation");
    }
}

} // namespace

void executeOperation(DataStack& stack, OperationOperand operand) {
    const auto type = static_cast<ValueType>(operand.id >> 8);
    const auto operation = static_cast<op::Operation>(operand.id & 0xFF);

    if (operation == op::Operation::ToNone &&
        (type == ValueType::Int || type == ValueType::Float ||
         type == ValueType::Bool || type == ValueType::Str)) {
        if (stack.pop().type() != type) {
            throw std::runtime_error("OP: operand type mismatch");
        }
        stack.push(Value{});
        return;
    }

    switch (type) {
        case ValueType::Array: runArray(stack, operation); return;
        case ValueType::Int: stack.push(op::runInt(stack, operation)); return;
        case ValueType::Float: stack.push(op::runFloat(stack, operation)); return;
        case ValueType::Bool: stack.push(op::runBool(stack, operation)); return;
        case ValueType::Str: stack.push(op::runStr(stack, operation)); return;
        default: throw std::runtime_error("OP: unsupported operand type");
    }
}

} // namespace instructions
