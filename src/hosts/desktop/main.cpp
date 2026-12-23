#include "desktop_host.h"
#include "hosts/shared/file_byte_source.hpp"
#include "vm/vm.h"

#include <algorithm>
#include <chrono>
#include <thread>
#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    const char* path = argc > 1 ? argv[1] : "./program_files/file.txt";

    try {
        decoder::FileByteSource source(path);
        DesktopHost host;
        nerpa::VM vm;

        vm.prepare(source);
        using namespace std::chrono_literals;
        constexpr auto pollInterval = 5000us;
        while (true) {
            if (const auto remaining = host.remainingDelayUs()) {
                std::this_thread::sleep_for(std::min(std::chrono::microseconds(remaining), pollInterval));
                continue;
            }
            if (vm.step(host) == nerpa::StepResult::Stopped) break;
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
