// leds.h
#pragma once
#include <cstddef>
#include <cstdint>
#include "pico/types.h"

class HolidayLeds {
public:
    HolidayLeds(const uint* pins, size_t count);
    void init();
    void step();   // Advance chase pattern by one LED
    void allOff(); // Turn all LEDs off
    void toggle(); // Toggle enable/disable
    bool isEnabled() const { return enabled_; }

private:
    const uint* pins_;
    size_t count_;
    bool enabled_ = true;
    uint8_t step_idx_ = 0;
};
