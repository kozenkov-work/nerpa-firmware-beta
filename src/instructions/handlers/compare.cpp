#include "instructions/instructions.h"

#include <stdexcept>
#include <string_view>

namespace instructions {
namespace {

bool isNumber(ValueType type) {
    return type == ValueType::Int || type == ValueType::Float;
}

double number(const Value& value) {
    if (value.type() == ValueType::Int) return value.get<Int>();
    return value.get<Float>();
}

std::string_view string(const Value& value) {
    const auto text = value.get<Str>();
    return text.len ? std::string_view{text.data, text.len} : std::string_view{};
}

bool equal(const Value& a, const Value& b) {
    if (isNumber(a.type()) && isNumber(b.type())) return number(a) == number(b);
    if (a.typeId() != b.typeId()) return false;
    switch (a.type()) {
        case ValueType::None: return true;
        case ValueType::Bool: return a.get<Bool>() == b.get<Bool>();
        case ValueType::Str: return string(a) == string(b);
        case ValueType::Array: return a.get<HeapRef>().sameObject(b.get<HeapRef>());
        default: throw std::runtime_error("EQ: unsupported operand type");
    }
}

} // namespace

void compare(DataStack& data, InstructionCode code) {
    const auto b = data.pop();
    const auto a = data.pop();
    if (code == InstructionCode::Eq) {
        data.push(Value{equal(a, b)});
        return;
    }
    if (!isNumber(a.type()) || !isNumber(b.type())) {
        throw std::runtime_error("LT/GT: expected two numbers");
    }
    data.push(Value{code == InstructionCode::Lt ? number(a) < number(b) : number(a) > number(b)});
}

} // namespace instructions
