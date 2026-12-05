#include "data/heap.h"

#include "data/value.h"
#include "data/detail/buffer_object.hpp"

HeapRef::HeapRef(Str text)
    : HeapRef(new BufferObject<char, ValueType::Str>(text)) {}

HeapRef::HeapRef(Array items)
    : HeapRef(new BufferObject<Value, ValueType::Array>(items)) {}

Str HeapRef::getStr() const {
    if (type() != ValueType::Str) throw std::bad_variant_access{};
    return static_cast<const BufferObject<char, ValueType::Str>&>(*object_).buffer;
}

Array HeapRef::getArray() const {
    if (type() != ValueType::Array) throw std::bad_variant_access{};
    return static_cast<const BufferObject<Value, ValueType::Array>&>(*object_).buffer;
}
