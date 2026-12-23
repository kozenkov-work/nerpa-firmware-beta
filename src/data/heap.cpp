#include "data/heap.h"

#include <vector>

#include "data/value.h"
#include "data/detail/buffer_object.hpp"

HeapRef::HeapRef(Str text)
    : HeapRef(new BufferObject<char, ValueType::Str>(text)) {}

struct HeapRef::ArrayObject final : Object {
    ArrayObject(Array items, ArrayType descriptor)
        : Object(ValueType::Array), descriptor(descriptor) {
        if (items.len) {
            if (!items.data) throw std::invalid_argument("Missing array data");
            elements.assign(items.data, items.data + items.len);
        }
    }

    void check(const Value& value) const {
        if (descriptor.id == ValueType::Array || value.typeId() != descriptor.element) {
            throw std::runtime_error("Array element type mismatch");
        }
    }

    ArrayType descriptor;
    std::vector<Value> elements;
};

HeapRef::HeapRef(Array items, ArrayType type)
    : HeapRef(new ArrayObject(items, type)) {}

Str HeapRef::getStr() const {
    if (type() != ValueType::Str) throw std::bad_variant_access{};
    return static_cast<const BufferObject<char, ValueType::Str>&>(*object_).buffer;
}

HeapRef::ArrayObject& HeapRef::arrayObject() const {
    if (type() != ValueType::Array) throw std::bad_variant_access{};
    return static_cast<ArrayObject&>(*object_);
}

Array HeapRef::getArray() const {
    const auto& elements = arrayObject().elements;
    return {elements.data(), elements.size()};
}

Value Value::emptyArray(ArrayType type) {
    return Value(HeapRef({}, type));
}

ValueType Value::typeId() const {
    if (type() != ValueType::Array) return type();
    return std::get<HeapRef>(data_).arrayObject().descriptor.id;
}

void Value::setElement(std::size_t index, Value value) {
    auto& array = std::get<HeapRef>(data_).arrayObject();
    array.check(value);
    array.elements.at(index) = std::move(value);
}

void Value::append(Array values) {
    auto& array = std::get<HeapRef>(data_).arrayObject();
    if (!values.len) return;
    if (!values.data) throw std::invalid_argument("Missing array data");
    for (std::size_t i = 0; i < values.len; ++i) array.check(values[i]);
    array.elements.insert(array.elements.end(), values.data, values.data + values.len);
}
