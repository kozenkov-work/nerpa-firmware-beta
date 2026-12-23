#pragma once

#include "data/heap.h"

#include <type_traits>
#include <variant>

class Value {
public:
    Value() = default;
    explicit Value(Int value) : data_(value) {}
    explicit Value(Float value) : data_(value) {}
    explicit Value(Bool value) : data_(value) {}

    // Copy the input range. Appending may invalidate borrowed array views.
    static Value fromString(Str text);
    static Value fromArray(Array items);
    static Value emptyArray(ArrayType type);
    ValueType typeId() const;
    void setElement(std::size_t index, Value value);
    void append(Array values);

    template <class T>
    T get() const & {
        if constexpr (std::is_same_v<T, Str>) {
            return std::get<HeapRef>(data_).getStr();
        } else if constexpr (std::is_same_v<T, Array>) {
            return std::get<HeapRef>(data_).getArray();
        } else {
            return std::get<T>(data_);
        }
    }

    // A view borrowed from a temporary Value could outlive its owner.
    template <class T, std::enable_if_t<std::is_same_v<T, Str> ||
                                            std::is_same_v<T, Array>, int> = 0>
    T get() const && = delete;

    ValueType type() const noexcept;

private:
    explicit Value(HeapRef ref) : data_(std::move(ref)) {}

    using Data = std::variant<std::monostate, Int, Float, Bool, HeapRef>;
    Data data_;
};
