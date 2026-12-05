#include "desktop_host.h"
#include "hosts/shared/file_byte_source.hpp"
#include "vm/vm.h"

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    const char* path = argc > 1 ? argv[1] : "./program_files/file.txt";

    try {
        decoder::FileByteSource source(path);
        DesktopHost host;
        nerpa::VM vm;

        vm.prepare(source);
        while (vm.step(host) == nerpa::StepResult::Continue) {}
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
