#pragma once

#include <cstddef>

// Borrows a contiguous range. Its owner must outlive the view's use.
template <class T>
struct BufferView {
    const T* data = nullptr;
    std::size_t len = 0;

    // Requires index < len.
    const T& operator[](std::size_t index) const noexcept {
        return data[index];
    }
};
