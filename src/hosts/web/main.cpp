#include "tokenizer.h"
#include "vm.h"
#include "web_host.h"

#include <emscripten.h>

#include <exception>
#include <iostream>
#include <string>

EM_ASYNC_JS(double, readWebPin, (int pin, int analog, double value), {
    return await Module['nerpaReadInput'](pin, Boolean(analog), value);
});

namespace {
void printLine(const std::string& text) {
    std::cout << text << '\n' << std::flush;
}

double readPin(int pin, bool analog, double value) {
    return readWebPin(pin, analog, value);
}

VM vm;
WebHost host(printLine, readPin);
std::string lastError;
bool ready = false;
}

extern "C" {

int nerpa_load_program(const char* text) {
    ready = false;
    lastError.clear();
    try {
        host = WebHost(printLine, readPin);
        vm.load_program(Tokenizer().loadFromString(text));
        host.startProgram();
        ready = true;
        return 1;
    } catch (const std::exception& error) {
        lastError = error.what();
        return -1;
    }
}

int nerpa_step() {
    if (!ready) return 0;
    if (host.isWaiting()) return 1;

    try {
        ready = vm.run_next_instruction(&host);
        return ready ? 1 : 0;
    } catch (const std::exception& error) {
        ready = false;
        lastError = error.what();
        return -1;
    }
}

const char* nerpa_last_error() {
    return lastError.c_str();
}

}
