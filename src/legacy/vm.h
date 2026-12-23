#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "stack.h"
#include "program.h"
#include "hosts/shared/host.h"

class LegacyHost : public BasicHost<double> {
public:
    virtual int timeDelay(double milliseconds) = 0;
    virtual double timeMillis() = 0;
};

class VM {
public:
    void run(const Program& program, LegacyHost* host);
    void load_program(Program program);
    // Executes one instruction unless stopped. Returns whether another step is possible.
    bool run_next_instruction(LegacyHost* host);

private:
    struct Execution {
        struct CallFrame {
            std::size_t returnIp;
            std::size_t stackBase;
            bool entryFunction;
        };

        Program program;
        std::vector<CallFrame> callStack;
        std::size_t loopIp = 0;
        std::uint32_t instructionCounter = 0;
        bool runningSetup = true;
    };

    Execution execution_;
    Stack stack_;
    std::size_t ip_ = 0;
    bool running_ = false;
};
