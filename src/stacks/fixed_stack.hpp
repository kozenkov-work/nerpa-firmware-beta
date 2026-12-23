#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <class T, std::size_t Capacity>
class FixedStack {
    static_assert(std::is_nothrow_move_constructible_v<T> &&
                  std::is_nothrow_move_assignable_v<T> &&
                  std::is_nothrow_default_constructible_v<T>,
                  "FixedStack needs non-throwing slot construction and reset");

public:
    void push(T value) {
        if (depth_ == Capacity) throw std::overflow_error("Stack is full");
        slots_[depth_] = std::move(value);
        ++depth_;
    }

    T pop() {
        if (empty()) throw std::underflow_error("Stack is empty");
        auto& slot = slots_[--depth_];
        T value = std::move(slot);
        slot = T{};
        return value;
    }

    // Borrow the top count values in push order until the next stack mutation.
    const T* topRange(std::size_t count) const {
        if (count > depth_) throw std::underflow_error("Too few stack values");
        return slots_.data() + (depth_ - count);
    }

    void clear() noexcept {
        while (depth_ > 0) slots_[--depth_] = T{};
    }

    bool empty() const noexcept { return depth_ == 0; }
    std::size_t size() const noexcept { return depth_; }
    static constexpr std::size_t capacity() noexcept { return Capacity; }

private:
    std::array<T, Capacity> slots_{};
    std::size_t depth_ = 0;
};
