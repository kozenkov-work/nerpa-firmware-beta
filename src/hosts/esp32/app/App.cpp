#include "App.h"
#include "Esp32Host.h"

#include <cstdio>
#include <exception>
#include <memory>
#include <stdexcept>

#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hosts/shared/file_byte_source.hpp"
#include "vm/vm.h"

namespace {
constexpr int MAX_LINES = 3;
constexpr std::size_t MAX_CONSOLE_LINES = 15;
}

// The source must outlive the VM. Keep both VM stacks off the app task stack.
struct App::Program {
    Program(App& app, const std::string& path)
        : source(path), host(&app, printFromHost) {
        vm.prepare(source);
    }

    decoder::FileByteSource source;
    Esp32Host host;
    nerpa::VM vm;
};

App::App() = default;
App::~App() = default;

bool App::setup() {
    std::printf("Nerpa: device starting\n");
    const bool buttonsReady = buttons_.begin();
    std::printf("Stage: button initialization finished (%s)\n",
                buttonsReady ? "OK" : "error");

    if (!display_.begin()) {
        std::printf("Display initialization failed\n");
        return false;
    }
    std::printf("Display configured: SSD1306 128x64, I2C 0x3C\n");

    display_.showMessage("Монтирование SD...");
    const unsigned long stackFreeWords = uxTaskGetStackHighWaterMark(nullptr);
    std::printf("Stage: first frame completed; stack high-water mark %lu words (%lu bytes)\n",
                stackFreeWords, stackFreeWords * sizeof(StackType_t));
    std::printf("Mounting SD card\n");
    if (!storage_.mount()) {
        display_.showMessage("Ошибка SD-карты!");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }

    updateScreen();
    return true;
}

void App::loop() {
    const Buttons::Events events = buttons_.read();
    switch (state_) {
        case State::Start:
            handleStart(events);
            break;
        case State::Settings:
            if (events.back) {
                state_ = State::Start;
                updateScreen();
            }
            break;
        case State::FileList:
            handleFileList(events);
            break;
        case State::Console:
            handleConsole(events);
            if (program_) tickProgram();
            break;
    }
    vTaskDelay(program_ ? 1 : pdMS_TO_TICKS(10));
}

void App::printFromHost(void* context, const std::string& text) {
    auto* app = static_cast<App*>(context);
    app->printToConsole(text);
    app->updateScreen();
}

bool App::loadFileList() {
    fileTopIndex_ = 0;
    return storage_.loadFileList(fileNames_);
}

void App::printToConsole(const std::string& text) {
    consoleLines_.push_back(text);
    if (consoleLines_.size() > MAX_CONSOLE_LINES) {
        consoleLines_.erase(consoleLines_.begin());
    }

    if (consoleAutoScroll_) {
        consoleScrollIndex_ = consoleLines_.size() > MAX_LINES
            ? static_cast<int>(consoleLines_.size()) - MAX_LINES : 0;
    }
}

void App::startProgram(const std::string& fileName) {
    consoleLines_.clear();
    consoleScrollIndex_ = 0;
    consoleAutoScroll_ = true;
    state_ = State::Console;

    printToConsole("Запуск: " + fileName);
    std::printf("Program selected: %s\n", fileName.c_str());
    updateScreen();

    try {
        if (!storage_.isProgramAvailable(fileName)) {
            throw std::runtime_error("Program file is not available: " + fileName);
        }

        program_ = std::make_unique<Program>(*this, storage_.programPath(fileName));
        printToConsole("Исполнение...");
        updateScreen();
    } catch (const std::exception& error) {
        stopProgram(std::string("Ошибка: ") + error.what());
    }
}

void App::tickProgram() {
    constexpr std::int64_t budgetUs = 3000;
    auto& host = program_->host;
    if (host.isWaiting()) return;

    try {
        const auto deadline = esp_timer_get_time() + budgetUs;
        do {
            if (program_->vm.step(host) == nerpa::StepResult::Stopped) {
                stopProgram("Программа завершена");
                return;
            }
        } while (!host.isWaiting() && esp_timer_get_time() < deadline);
    } catch (const std::exception& error) {
        stopProgram(std::string("Ошибка: ") + error.what());
    }
}

void App::stopProgram(const std::string& message) {
    program_.reset();
    std::printf("%s\n", message.c_str());
    printToConsole(message);
    updateScreen();
}

void App::updateScreen() {
    switch (state_) {
        case State::Start:
            display_.showStartMenu(startMenuIndex_);
            break;
        case State::Settings:
            display_.showSettings();
            break;
        case State::FileList:
            display_.showFileList(fileNames_, fileMenuIndex_, fileTopIndex_);
            break;
        case State::Console:
            display_.showConsole(consoleLines_, consoleScrollIndex_);
            break;
    }
}

void App::handleStart(const Buttons::Events& events) {
    if (events.up && startMenuIndex_ > 0) --startMenuIndex_;
    if (events.down && startMenuIndex_ < 1) ++startMenuIndex_;
    if (events.select) {
        if (startMenuIndex_ == 0) {
            state_ = State::Settings;
        } else {
            if (!loadFileList()) {
                display_.showMessage("Ошибка чтения SD!");
                return;
            }
            fileMenuIndex_ = 0;
            state_ = State::FileList;
        }
    }
    if (events.any()) updateScreen();
}

void App::handleFileList(const Buttons::Events& events) {
    if (events.up && fileMenuIndex_ > 0) --fileMenuIndex_;
    if (events.down && fileMenuIndex_ < static_cast<int>(fileNames_.size()) - 1) {
        ++fileMenuIndex_;
    }
    if (events.back) state_ = State::Start;
    if (events.select && !fileNames_.empty()) startProgram(fileNames_[fileMenuIndex_]);

    if (fileMenuIndex_ < fileTopIndex_) fileTopIndex_ = fileMenuIndex_;
    else if (fileMenuIndex_ >= fileTopIndex_ + MAX_LINES) {
        fileTopIndex_ = fileMenuIndex_ - MAX_LINES + 1;
    }
    if (events.any()) updateScreen();
}

void App::handleConsole(const Buttons::Events& events) {
    if (events.up && consoleScrollIndex_ > 0) {
        --consoleScrollIndex_;
        consoleAutoScroll_ = false;
    }
    if (events.down && consoleScrollIndex_ + MAX_LINES < static_cast<int>(consoleLines_.size())) {
        ++consoleScrollIndex_;
        if (consoleScrollIndex_ + MAX_LINES >= static_cast<int>(consoleLines_.size())) {
            consoleAutoScroll_ = true;
        }
    }
    if (events.back || events.reset) {
        if (program_) {
            stopProgram("Программа остановлена");
            if (!events.back) return;
        }
        state_ = State::FileList;
    }
    if (events.any()) updateScreen();
}
