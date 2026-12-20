// leds.cpp
#include "leds.h"
#include "pico/stdlib.h"

HolidayLeds::HolidayLeds(const uint* pins, size_t count)
    : pins_(pins), count_(count) {}

void HolidayLeds::init() {
    for (size_t i = 0; i < count_; ++i) {
        gpio_init(pins_[i]);
        gpio_set_dir(pins_[i], GPIO_OUT);
        gpio_put(pins_[i], 0);
    }
}

void HolidayLeds::step() {
    if (!enabled_ || count_ == 0) {
        allOff();
        return;
    }
    for (size_t i = 0; i < count_; ++i) {
        gpio_put(pins_[i], (i == (step_idx_ % count_)) ? 1 : 0);
    }
    step_idx_ = static_cast<uint8_t>((step_idx_ + 1) % count_);
}

void HolidayLeds::allOff() {
    for (size_t i = 0; i < count_; ++i) {
        gpio_put(pins_[i], 0);
    }
}

void HolidayLeds::toggle() {
    enabled_ = !enabled_;
    if (!enabled_) {
        allOff();
    }
}
