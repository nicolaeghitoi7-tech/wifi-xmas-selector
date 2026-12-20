// web_server.h
#pragma once
#include <cstdint>
#include "matrix.h"

struct WebCommand {
    bool has_song = false;
    int song_index = 0;
    bool has_pause_toggle = false;
    bool has_stop = false;
    bool has_matrix_mode = false;
    MatrixMode matrix_mode = MatrixMode::ANIMATE;
    bool has_led_toggle = false;
};

class WebServer {
public:
    bool start(uint16_t port = 80);
    bool pollCommand(WebCommand& out);
};
