// buzzer.h
#pragma once
#include <cstddef>
#include <cstdint>
#include "pico/types.h"
#include "songs.h"

class Buzzer {
public:
    Buzzer(uint gpio_pin1, uint gpio_pin2);
    void init();
    void playSong(size_t song_index);
    void pause();
    void resume();
    void stop();
    void update(); // Non-blocking; call frequently in main loop

    bool isPlaying() const { return playing_; }
    bool isPaused() const { return paused_; }
    size_t currentSongIndex() const { return current_song_; }
    bool noteChangedThisTick() const { return note_changed_; }

private:
    void initPin(uint pin, uint& slice, uint& channel);
    void setChannelFreq(uint slice, uint channel, uint16_t freq_hz);
    void setFrequencies(uint16_t freq1, uint16_t freq2);

    uint pin1_, pin2_;
    uint slice1_ = 0, channel1_ = 0;
    uint slice2_ = 0, channel2_ = 0;

    bool playing_ = false;
    bool paused_ = false;
    bool in_gap_ = false;
    bool note_changed_ = false;
    size_t current_song_ = 0;
    size_t note_index_ = 0;
    uint32_t next_event_ms_ = 0;
    uint32_t remaining_ms_ = 0;
};
