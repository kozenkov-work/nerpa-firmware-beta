#include "Esp32Host.h"

#include <cmath>
#include <cstdio>

#include "esp_err.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

Esp32Host::Esp32Host(void* context, ConsolePrinter consolePrinter, StopChecker stopChecker)
    : context_(context), consolePrinter_(consolePrinter), stopChecker_(stopChecker) {}

void Esp32Host::startProgram() {
    programStartUs_ = esp_timer_get_time();
}

void Esp32Host::debugPrint(const std::string& text) {
    std::printf("%s\n", text.c_str());
    consolePrinter_(context_, text);
}

bool Esp32Host::shouldStop() {
    return stopChecker_(context_);
}

int Esp32Host::timeDelay(double milliseconds) {
    const double ticks = std::ceil(milliseconds / portTICK_PERIOD_MS);
    if (ticks > portMAX_DELAY) {
        std::printf("time_delay(%f): timeout is too large\n", milliseconds);
        return ESP_ERR_INVALID_ARG;
    }
    vTaskDelay(static_cast<TickType_t>(ticks));
    return ESP_OK;
}

double Esp32Host::timeMillis() {
    return static_cast<double>(esp_timer_get_time() - programStartUs_) / 1000.0;
}

int Esp32Host::pinMode(int pin, int mode) {
    return gpio_.pinMode(pin, mode);
}

int Esp32Host::digitalWrite(int pin, int value) {
    return gpio_.digitalWrite(pin, value);
}

int Esp32Host::digitalRead(int pin) {
    return gpio_.digitalRead(pin);
}

int Esp32Host::analogWrite(int pin, int value) {
    return gpio_.analogWrite(pin, value);
}

int Esp32Host::analogRead(int pin) {
    return gpio_.analogRead(pin);
}
