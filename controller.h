// controller.h
#pragma once
#include <cstddef>
#include <cstdint>
#include "button.h"
#include "buzzer.h"
#include "leds.h"
#include "matrix.h"
#include "web_server.h"

enum class SystemState : uint8_t {
    Idle = 0,
    Playing = 1,
    Paused = 2
};

class MusicBoxController {
public:
    MusicBoxController(Button& button,
                       WebServer& server,
                       Buzzer& buzzer,
                       MatrixDisplay& matrix,
                       HolidayLeds& leds);
    void init();
    void update(); // Non-blocking tick called from main loop
    SystemState state() const { return state_; }

private:
    void handleWebCommand(const WebCommand& cmd);
    void handlePlayPauseToggle(const char* source);
    void startSong(size_t index);
    void pausePlayback();
    void resumePlayback();
    void stopPlayback();
    void setState(SystemState next_state);
    static const char* stateName(SystemState s);

    Button& button_;
    WebServer& server_;
    Buzzer& buzzer_;
    MatrixDisplay& matrix_;
    HolidayLeds& leds_;

    SystemState state_ = SystemState::Idle;
    size_t selected_song_ = 0;
};
