#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <new>

// Include in one translation unit of a single-threaded benchmark executable.
namespace benchmark {

struct alignas(std::max_align_t) Allocation {
    std::size_t size;
};

std::size_t liveBytes = 0;
std::size_t peakBytes = 0;
std::size_t allocationCount = 0;

void* allocate(std::size_t size) {
    if (size > std::numeric_limits<std::size_t>::max() - sizeof(Allocation)) {
        throw std::bad_alloc{};
    }
    auto* memory = std::malloc(sizeof(Allocation) + std::max<std::size_t>(size, 1));
    if (!memory) throw std::bad_alloc{};
    auto* entry = ::new (memory) Allocation{size};
    liveBytes += size;
    peakBytes = std::max(peakBytes, liveBytes);
    ++allocationCount;
    return entry + 1;
}

void release(void* memory) noexcept {
    if (!memory) return;
    auto* entry = static_cast<Allocation*>(memory) - 1;
    liveBytes -= entry->size;
    std::free(entry);
}

} // namespace benchmark

void* operator new(std::size_t size) { return benchmark::allocate(size); }
void* operator new[](std::size_t size) { return benchmark::allocate(size); }
void operator delete(void* memory) noexcept { benchmark::release(memory); }
void operator delete[](void* memory) noexcept { benchmark::release(memory); }
void operator delete(void* memory, std::size_t) noexcept { benchmark::release(memory); }
void operator delete[](void* memory, std::size_t) noexcept { benchmark::release(memory); }
