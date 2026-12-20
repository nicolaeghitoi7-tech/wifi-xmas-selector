// matrix.h
#pragma once
#include <cstdint>
#include "hardware/spi.h"

enum class MatrixMode : uint8_t {
    ANIMATE = 0,
    STILL  = 1,
    OFF     = 2
};

class MatrixDisplay {
public:
    MatrixDisplay(spi_inst_t* spi, uint pin_sck, uint pin_mosi, uint pin_cs);
    void init();
    void setMode(MatrixMode mode);
    void setAnimation(uint8_t anim_id);
    void clear();
    void update(); // Non-blocking; call in main loop

    MatrixMode mode() const { return mode_; }

private:
    void writeReg(uint8_t reg, uint8_t val);
    void drawRows(const uint8_t rows[8]);

    spi_inst_t* spi_;
    uint pin_sck_, pin_mosi_, pin_cs_;
    MatrixMode mode_ = MatrixMode::ANIMATE;
    uint8_t current_anim_ = 0;
    uint8_t frame_ = 0;
    uint32_t last_frame_ms_ = 0;
};
