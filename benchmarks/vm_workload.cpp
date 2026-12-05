#include "allocation_counter.hpp"
#include "hosts/desktop/desktop_host.h"

#ifdef NERPA_BENCH_LEGACY
#include "legacy/tokenizer.h"
#include "legacy/vm.h"
using MeasuredVM = VM;
#else
#include "hosts/shared/file_byte_source.hpp"
#include "vm/vm.h"
using MeasuredVM = nerpa::VM;
#endif

#include <chrono>
#include <cstdio>
#include <stdexcept>

namespace {

class BenchmarkHost : public DesktopHost {
public:
    void debugPrint(const std::string& value) override {
        if (value != "ok") throw std::runtime_error("Incorrect workload result");
        finished = true;
    }

    bool finished = false;
};

} // namespace

int main(int argc, char** argv) {
    if (argc != 2) throw std::runtime_error("Expected one program path");

    using Clock = std::chrono::steady_clock;
    const auto baseline = benchmark::liveBytes;
    const auto startAllocations = benchmark::allocationCount;
    benchmark::peakBytes = baseline;
    const auto start = Clock::now();
    MeasuredVM vm;
    BenchmarkHost host;

#ifdef NERPA_BENCH_LEGACY
    vm.load_program(Tokenizer().load(argv[1]));
    host.startProgram();
#else
    decoder::FileByteSource source(argv[1]);
    vm.prepare(source);
#endif
    const auto prepared = Clock::now();
    const auto preparePeak = benchmark::peakBytes - baseline;
    const auto preparedHeap = benchmark::liveBytes - baseline;
    benchmark::peakBytes = benchmark::liveBytes;

    std::size_t steps = 0;
    while (!host.finished) {
        if (++steps > 200000) throw std::runtime_error("Workload exceeded step limit");
#ifdef NERPA_BENCH_LEGACY
        const bool running = vm.run_next_instruction(&host);
#else
        const bool running = vm.step(host) == nerpa::StepResult::Continue;
#endif
        if (!running) throw std::runtime_error("VM stopped before the result");
    }

    const auto finished = Clock::now();
    const auto runPeak = benchmark::peakBytes - baseline;
    const auto allocations = benchmark::allocationCount - startAllocations;
    std::printf("%zu,%zu,%zu,%zu,%zu,%zu,%.3f,%.3f\n", steps, sizeof(vm), preparedHeap,
                preparePeak, runPeak, allocations,
                std::chrono::duration<double, std::milli>(prepared - start).count(),
                std::chrono::duration<double, std::milli>(finished - prepared).count());
}
