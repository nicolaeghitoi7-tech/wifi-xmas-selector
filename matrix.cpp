// matrix.cpp
#include "matrix.h"
#include "pico/stdlib.h"

static constexpr uint8_t ANIM_COUNT  = 4;
static constexpr uint8_t FRAME_COUNT = 4;
static constexpr uint32_t FRAME_MS   = 280;

// 4 Holiday Animations x 4 Frames x 8 Rows
static constexpr uint8_t ANIMS[ANIM_COUNT][FRAME_COUNT][8] = {
    // 0: Rotating Snowflake (+ -> 22 deg CW -> X -> 67 deg CW)
    {
        {0x18, 0x18, 0x5A, 0xFF, 0xFF, 0x5A, 0x18, 0x18},
        {0x08, 0x4A, 0x3C, 0xFE, 0x7F, 0x3C, 0x52, 0x10},
        {0x81, 0x5A, 0x3C, 0x66, 0x66, 0x3C, 0x5A, 0x81},
        {0x10, 0x52, 0x3C, 0x7F, 0xFE, 0x3C, 0x4A, 0x08}
    },

    // 1: Present Opening Its Lid (closed -> lid lifts -> popped open w/ sparkles -> closing)
    {
        {0x00, 0x24, 0xFF, 0x5A, 0x7E, 0x5A, 0x5A, 0x7E},
        {0x24, 0xFF, 0x00, 0x5A, 0x7E, 0x5A, 0x5A, 0x7E},
        {0xFF, 0x24, 0x18, 0x42, 0x7E, 0x5A, 0x5A, 0x7E},
        {0x24, 0xFF, 0x00, 0x5A, 0x7E, 0x5A, 0x5A, 0x7E}
    },

    // 2: Winking Snowman Face (top hat + 2x2 eyes: open -> open -> wink -> cheeky wink)
    {
        {0x3C, 0x7E, 0x00, 0x66, 0x66, 0x00, 0x42, 0x3C},
        {0x3C, 0x7E, 0x00, 0x66, 0x66, 0x00, 0x42, 0x3C},
        {0x3C, 0x7E, 0x00, 0x60, 0x66, 0x00, 0x42, 0x3C},
        {0x3C, 0x7E, 0x00, 0x60, 0x66, 0x00, 0x46, 0x38}
    },

    // 3: Twinkling Christmas Tree (blinking star + alternating ornaments)
    {
        {0x18, 0x18, 0x3C, 0x6E, 0x3C, 0x76, 0xDF, 0x18},
        {0x00, 0x18, 0x3C, 0x7E, 0x3C, 0x7E, 0xFF, 0x18},
        {0x18, 0x18, 0x3C, 0x76, 0x3C, 0x6E, 0xFB, 0x18},
        {0x3C, 0x18, 0x3C, 0x7E, 0x3C, 0x7E, 0xFF, 0x18}
    }
};

MatrixDisplay::MatrixDisplay(spi_inst_t* spi, uint pin_sck, uint pin_mosi, uint pin_cs)
    : spi_(spi), pin_sck_(pin_sck), pin_mosi_(pin_mosi), pin_cs_(pin_cs) {}

void MatrixDisplay::init() {
    spi_init(spi_, 1000 * 1000); // 1 MHz SPI
    gpio_set_function(pin_sck_, GPIO_FUNC_SPI);
    gpio_set_function(pin_mosi_, GPIO_FUNC_SPI);

    gpio_init(pin_cs_);
    gpio_set_dir(pin_cs_, GPIO_OUT);
    gpio_put(pin_cs_, 1);

    writeReg(0x0F, 0x00); // Display test: off
    writeReg(0x09, 0x00); // Decode mode: none
    writeReg(0x0B, 0x07); // Scan limit: all 8 rows
    writeReg(0x0A, 0x04); // Intensity: medium
    writeReg(0x0C, 0x01); // Shutdown: normal operation

    clear();
    last_frame_ms_ = to_ms_since_boot(get_absolute_time());
    drawRows(ANIMS[current_anim_][0]);
}

void MatrixDisplay::writeReg(uint8_t reg, uint8_t val) {
    uint8_t buf[2] = {reg, val};
    gpio_put(pin_cs_, 0);
    spi_write_blocking(spi_, buf, 2);
    gpio_put(pin_cs_, 1);
}

void MatrixDisplay::drawRows(const uint8_t rows[8]) {
    for (uint8_t r = 0; r < 8; ++r) {
        writeReg(r + 1, rows[r]);
    }
}

void MatrixDisplay::clear() {
    uint8_t blank[8] = {};
    drawRows(blank);
}

void MatrixDisplay::setMode(MatrixMode mode) {
    mode_ = mode;
    if (mode_ == MatrixMode::OFF) {
        clear();
    } else if (mode_ == MatrixMode::STILL) {
        drawRows(ANIMS[current_anim_][0]);
    } else if (mode_ == MatrixMode::ANIMATE) {
        frame_ = 0;
        last_frame_ms_ = to_ms_since_boot(get_absolute_time());
        drawRows(ANIMS[current_anim_][frame_]);
    }
}

void MatrixDisplay::setAnimation(uint8_t anim_id) {
    current_anim_ = anim_id % ANIM_COUNT;
    frame_ = 0;
    last_frame_ms_ = to_ms_since_boot(get_absolute_time());
    if (mode_ != MatrixMode::OFF) {
        drawRows(ANIMS[current_anim_][0]);
    }
}

void MatrixDisplay::update() {
    if (mode_ != MatrixMode::ANIMATE) return;

    uint32_t now = to_ms_since_boot(get_absolute_time());
    if (now - last_frame_ms_ >= FRAME_MS) {
        last_frame_ms_ = now;
        frame_ = (frame_ + 1) % FRAME_COUNT;
        drawRows(ANIMS[current_anim_][frame_]);
    }
}
