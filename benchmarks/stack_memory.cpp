#include "allocation_counter.hpp"

#ifdef NERPA_BENCH_LEGACY
#include "legacy/stack.h"
using MeasuredStack = Stack;
#else
#include "stacks/data_stack.h"
using MeasuredStack = DataStack;
#endif

#include <array>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace {

using benchmark::allocationCount;
using benchmark::liveBytes;
using benchmark::peakBytes;

Value makeText(const char* bytes, std::size_t size) {
#ifdef NERPA_BENCH_LEGACY
    return Value(std::string(bytes, size));
#else
    return Value::fromString({bytes, size});
#endif
}

template <class Fill>
void measure(const char* scenario, Fill fill) {
    const auto baseline = liveBytes;
    const auto startCount = allocationCount;
    peakBytes = baseline;

    std::size_t depth;
    std::size_t heap;
    std::size_t peak;
    std::size_t allocations;
    {
        MeasuredStack stack;
        fill(stack);
        depth = stack.size();
        heap = liveBytes - baseline;
        peak = peakBytes - baseline;
        allocations = allocationCount - startCount;
    }
    if (liveBytes != baseline) std::abort();

    std::printf("%s,%zu,%zu,%zu,%zu,%zu,%zu\n", scenario, depth,
                sizeof(MeasuredStack), heap, peak, sizeof(MeasuredStack) + heap, allocations);
}

void fillNumbers(MeasuredStack& stack, int count) {
    for (int i = 0; i < count; ++i) stack.push(Value{i});
}

} // namespace

int main() {
    constexpr int depth = 128;
    std::array<char, 256> bytes;
    bytes.fill('x');

    std::printf("sizeof(Value): %zu bytes\n", sizeof(Value));
    std::puts("scenario,depth,stack_object_bytes,live_heap_bytes,peak_heap_bytes,total_live_bytes,allocations");
    measure("numbers-8", [](MeasuredStack& stack) { fillNumbers(stack, 8); });
    measure("numbers-128", [](MeasuredStack& stack) { fillNumbers(stack, depth); });
    measure("short-strings", [&](MeasuredStack& stack) {
        for (int i = 0; i < depth; ++i) {
            bytes[0] = static_cast<char>(i);
            stack.push(makeText(bytes.data(), 8));
        }
    });
    measure("long-strings", [&](MeasuredStack& stack) {
        for (int i = 0; i < depth; ++i) {
            bytes[0] = static_cast<char>(i);
            stack.push(makeText(bytes.data(), bytes.size()));
        }
    });
    measure("shared-long-string", [&](MeasuredStack& stack) {
        const auto text = makeText(bytes.data(), bytes.size());
        for (int i = 0; i < depth; ++i) stack.push(text);
    });
}
