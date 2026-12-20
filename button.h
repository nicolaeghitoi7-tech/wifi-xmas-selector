// button.h
#pragma once
#include <cstdint>
#include "pico/types.h"

class Button {
public:
    explicit Button(uint gpio_pin, uint32_t debounce_ms = 50);
    void init();
    void update();       // call in main loop
    bool consumePress(); // returns true once per button press

private:
    uint pin_;
    uint32_t debounce_ms_;
    bool last_raw_pressed_ = false;
    bool stable_pressed_ = false;
    bool press_event_ = false;
    uint32_t last_change_ms_ = 0;
};
