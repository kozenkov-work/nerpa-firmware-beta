#include "data/value.h"

Value Value::fromString(Str text) {
    return Value(HeapRef(text));
}

Value Value::fromArray(Array items) {
    return Value(HeapRef(items, {ValueType::Array, ValueType::None}));
}

ValueType Value::type() const noexcept {
    if (std::holds_alternative<Int>(data_)) return ValueType::Int;
    if (std::holds_alternative<Float>(data_)) return ValueType::Float;
    if (std::holds_alternative<Bool>(data_)) return ValueType::Bool;
    if (const auto* ref = std::get_if<HeapRef>(&data_)) return ref->type();
    return ValueType::None;
}
