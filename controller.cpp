// controller.cpp
#include "controller.h"
#include "songs.h"
#include <cstdio>

MusicBoxController::MusicBoxController(Button& button,
                                       WebServer& server,
                                       Buzzer& buzzer,
                                       MatrixDisplay& matrix,
                                       HolidayLeds& leds)
    : button_(button),
      server_(server),
      buzzer_(buzzer),
      matrix_(matrix),
      leds_(leds) {}

void MusicBoxController::init() {
    button_.init();
    buzzer_.init();
    matrix_.init();
    leds_.init();
    printf("[STATE] Initialized in %s\n", stateName(state_));
}

const char* MusicBoxController::stateName(SystemState s) {
    switch (s) {
        case SystemState::Idle:    return "Idle";
        case SystemState::Playing: return "Playing";
        case SystemState::Paused:  return "Paused";
    }
    return "Unknown";
}

void MusicBoxController::setState(SystemState next_state) {
    if (state_ == next_state) return;
    printf("[STATE] %s -> %s\n", stateName(state_), stateName(next_state));
    state_ = next_state;
}

void MusicBoxController::startSong(size_t index) {
    selected_song_ = index;
    const Song& s = SONGS[selected_song_];
    buzzer_.playSong(selected_song_);
    matrix_.setAnimation(s.anim_id);
    if (matrix_.mode() == MatrixMode::OFF) {
        matrix_.setMode(MatrixMode::ANIMATE);
    }
    leds_.step();
    printf("[AUDIO] Playing song %zu: %s\n", selected_song_, s.title);
    setState(SystemState::Playing);
}

void MusicBoxController::pausePlayback() {
    if (state_ != SystemState::Playing) return;
    buzzer_.pause();
    leds_.allOff();
    setState(SystemState::Paused);
}

void MusicBoxController::resumePlayback() {
    if (state_ != SystemState::Paused) return;
    buzzer_.resume();
    leds_.step();
    setState(SystemState::Playing);
}

void MusicBoxController::stopPlayback() {
    buzzer_.stop();
    leds_.allOff();
    setState(SystemState::Idle);
}

void MusicBoxController::handlePlayPauseToggle(const char* source) {
    printf("[INPUT] Play/Pause triggered via %s\n", source);
    if (state_ == SystemState::Idle) {
        startSong(selected_song_);
    } else if (state_ == SystemState::Playing) {
        pausePlayback();
    } else {
        resumePlayback();
    }
}

void MusicBoxController::handleWebCommand(const WebCommand& cmd) {
    if (cmd.has_song) {
        if (cmd.song_index < 0 || static_cast<size_t>(cmd.song_index) >= SONG_COUNT) {
            printf("[WARN] Ignored out-of-range song index: %d\n", cmd.song_index);
        } else {
            startSong(static_cast<size_t>(cmd.song_index));
        }
    }
    if (cmd.has_pause_toggle) {
        handlePlayPauseToggle("Web UI");
    }
    if (cmd.has_stop) {
        printf("[INPUT] Stop triggered via Web UI\n");
        stopPlayback();
    }
    if (cmd.has_matrix_mode) {
        matrix_.setMode(cmd.matrix_mode);
    }
    if (cmd.has_led_toggle) {
        leds_.toggle();
        printf("[LEDS] Holiday LEDs %s\n", leds_.isEnabled() ? "enabled" : "disabled");
    }
}

void MusicBoxController::update() {
    // 1. Poll physical hardware input (debounced)
    button_.update();
    if (button_.consumePress()) {
        handlePlayPauseToggle("GP16 Button");
    }

    // 2. Poll Wi-Fi HTTP commands
    WebCommand cmd;
    if (server_.pollCommand(cmd)) {
        handleWebCommand(cmd);
    }

    // 3. Update non-blocking outputs
    buzzer_.update();
    if (state_ != SystemState::Paused) {
        matrix_.update(); // Freeze matrix on current frame while Paused
    }

    // 4. Sync LEDs to note transitions & detect natural song completion
    if (state_ == SystemState::Playing) {
        if (!buzzer_.isPlaying()) {
            leds_.allOff();
            printf("[AUDIO] Song finished\n");
            setState(SystemState::Idle);
        } else if (buzzer_.noteChangedThisTick()) {
            leds_.step();
        }
    }
}
