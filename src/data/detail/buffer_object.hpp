#pragma once

#include "data/heap.h"

#include <algorithm>
#include <memory>
#include <stdexcept>

template <class T, ValueType Kind>
struct HeapRef::BufferObject final : Object {
    explicit BufferObject(BufferView<T> input)
        : Object(Kind), buffer(copy(input)) {}

    ~BufferObject() override { delete[] buffer.data; }

    BufferObject(const BufferObject&) = delete;
    BufferObject& operator=(const BufferObject&) = delete;

    const BufferView<T> buffer;

private:
    static BufferView<T> copy(BufferView<T> input) {
        if (input.len == 0) return {};
        if (!input.data) throw std::invalid_argument("BufferObject: missing buffer data");

        // Guard the array until construction and population both succeed.
        std::unique_ptr<T[]> elements(new T[input.len]);
        std::copy_n(input.data, input.len, elements.get());
        return {elements.release(), input.len};
    }
};
