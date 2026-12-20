// button.cpp
#include "button.h"
#include "pico/stdlib.h"

Button::Button(uint gpio_pin, uint32_t debounce_ms)
    : pin_(gpio_pin), debounce_ms_(debounce_ms) {}

void Button::init() {
    gpio_init(pin_);
    gpio_set_dir(pin_, GPIO_IN);
    gpio_pull_up(pin_); // Active-low: pressed reads 0
    last_change_ms_ = to_ms_since_boot(get_absolute_time());
}

void Button::update() {
    bool raw_pressed = !gpio_get(pin_);
    uint32_t now = to_ms_since_boot(get_absolute_time());

    if (raw_pressed != last_raw_pressed_) {
        last_raw_pressed_ = raw_pressed;
        last_change_ms_ = now;
    }

    if ((now - last_change_ms_) >= debounce_ms_ && raw_pressed != stable_pressed_) {
        stable_pressed_ = raw_pressed;
        if (stable_pressed_) {
            press_event_ = true;
        }
    }
}

bool Button::consumePress() {
    if (!press_event_) return false;
    press_event_ = false;
    return true;
}
