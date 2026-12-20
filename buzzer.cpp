// buzzer.cpp
#include "buzzer.h"
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

static constexpr uint32_t NOTE_GAP_MS = 25;

Buzzer::Buzzer(uint gpio_pin1, uint gpio_pin2)
    : pin1_(gpio_pin1), pin2_(gpio_pin2) {}

void Buzzer::initPin(uint pin, uint& slice, uint& channel) {
    gpio_set_function(pin, GPIO_FUNC_PWM);
    slice = pwm_gpio_to_slice_num(pin);
    channel = pwm_gpio_to_channel(pin);

    pwm_config cfg = pwm_get_default_config();
    float divider = static_cast<float>(clock_get_hz(clk_sys)) / 1000000.0f;
    pwm_config_set_clkdiv(&cfg, divider);
    pwm_init(slice, &cfg, true);
}

void Buzzer::init() {
    initPin(pin1_, slice1_, channel1_);
    initPin(pin2_, slice2_, channel2_);
    setFrequencies(0, 0);
}

void Buzzer::setChannelFreq(uint slice, uint channel, uint16_t freq_hz) {
    if (freq_hz == 0) {
        pwm_set_chan_level(slice, channel, 0);
        return;
    }
    uint32_t wrap = (1000000u / freq_hz) - 1u;
    if (wrap > 65535u) wrap = 65535u;
    pwm_set_wrap(slice, static_cast<uint16_t>(wrap));
    pwm_set_chan_level(slice, channel, static_cast<uint16_t>(wrap / 2));
}

void Buzzer::setFrequencies(uint16_t freq1, uint16_t freq2) {
    setChannelFreq(slice1_, channel1_, freq1);
    setChannelFreq(slice2_, channel2_, freq2);
}

void Buzzer::playSong(size_t song_index) {
    if (song_index >= SONG_COUNT) return;
    current_song_ = song_index;
    note_index_ = 0;
    playing_ = true;
    paused_ = false;
    in_gap_ = false;
    note_changed_ = true;
    remaining_ms_ = 0;

    const Note& n = SONGS[current_song_].notes[0];
    setFrequencies(n.freq1, n.freq2);
    next_event_ms_ = to_ms_since_boot(get_absolute_time()) + n.duration_ms;
}

void Buzzer::pause() {
    if (!playing_ || paused_) return;
    uint32_t now = to_ms_since_boot(get_absolute_time());
    int32_t diff = static_cast<int32_t>(next_event_ms_ - now);
    remaining_ms_ = (diff > 0) ? static_cast<uint32_t>(diff) : 0;
    paused_ = true;
    setFrequencies(0, 0);
}

void Buzzer::resume() {
    if (!playing_ || !paused_) return;
    paused_ = false;
    next_event_ms_ = to_ms_since_boot(get_absolute_time()) + remaining_ms_;
    if (!in_gap_ && note_index_ < SONGS[current_song_].length) {
        const Note& n = SONGS[current_song_].notes[note_index_];
        setFrequencies(n.freq1, n.freq2);
    }
}

void Buzzer::stop() {
    playing_ = false;
    paused_ = false;
    in_gap_ = false;
    note_changed_ = false;
    remaining_ms_ = 0;
    setFrequencies(0, 0);
}

void Buzzer::update() {
    note_changed_ = false;
    if (!playing_ || paused_) return;

    uint32_t now = to_ms_since_boot(get_absolute_time());
    if (static_cast<int32_t>(now - next_event_ms_) < 0) return;

    if (!in_gap_) {
        setFrequencies(0, 0);
        in_gap_ = true;
        next_event_ms_ = now + NOTE_GAP_MS;
        return;
    }

    in_gap_ = false;
    note_index_++;
    if (note_index_ >= SONGS[current_song_].length) {
        stop();
        return;
    }

    const Note& n = SONGS[current_song_].notes[note_index_];
    setFrequencies(n.freq1, n.freq2);
    next_event_ms_ = now + n.duration_ms;
    note_changed_ = true;
}
