#pragma once
#include <cstddef>
#include <cstdint>

struct Note {
    uint16_t freq1; // Buzzer 1 (GP15): Melody
    uint16_t freq2; // Buzzer 2 (GP12): Harmony / Bass
    uint16_t duration_ms;
};

struct Song {
    const char* title;
    const Note* notes;
    size_t length;
    uint8_t anim_id; // 0 = Snowflake, 1 = Present, 2 = Snowman, 3 = Tree
};

// Pitch table (Hz)
constexpr uint16_t NOTE_REST = 0;
constexpr uint16_t NOTE_G3   = 196;
constexpr uint16_t NOTE_A3   = 220;
constexpr uint16_t NOTE_B3   = 247;
constexpr uint16_t NOTE_C4   = 262;
constexpr uint16_t NOTE_D4   = 294;
constexpr uint16_t NOTE_DS4  = 311;
constexpr uint16_t NOTE_E4   = 330;
constexpr uint16_t NOTE_F4   = 349;
constexpr uint16_t NOTE_FS4  = 370;
constexpr uint16_t NOTE_G4   = 392;
constexpr uint16_t NOTE_GS4  = 415;
constexpr uint16_t NOTE_A4   = 440;
constexpr uint16_t NOTE_B4   = 494;
constexpr uint16_t NOTE_C5   = 523;
constexpr uint16_t NOTE_D5   = 587;
constexpr uint16_t NOTE_DS5  = 622;
constexpr uint16_t NOTE_E5   = 659;
constexpr uint16_t NOTE_F5   = 698;
constexpr uint16_t NOTE_FS5  = 740;
constexpr uint16_t NOTE_G5   = 784;

// 1. Jingle Bells
inline constexpr Note SONG_JINGLE_BELLS[] = {
    {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_G4, 440},
    {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_G4, 440},
    {NOTE_E5, NOTE_C4, 220}, {NOTE_G5, NOTE_E4, 220}, {NOTE_C5, NOTE_E4, 330}, {NOTE_D5, NOTE_F4, 110}, {NOTE_E5, NOTE_C4, 880},
    {NOTE_F5, NOTE_F4, 220}, {NOTE_F5, NOTE_A4, 220}, {NOTE_F5, NOTE_F4, 330}, {NOTE_F5, NOTE_A4, 110},
    {NOTE_F5, NOTE_A4, 220}, {NOTE_E5, NOTE_G4, 220}, {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_G4, 110}, {NOTE_E5, NOTE_C4, 110},
    {NOTE_E5, NOTE_G4, 220}, {NOTE_D5, NOTE_F4, 220}, {NOTE_D5, NOTE_G4, 220}, {NOTE_E5, NOTE_G4, 220}, {NOTE_D5, NOTE_G4, 440}, {NOTE_G5, NOTE_B4, 440},
    {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_G4, 440},
    {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_G4, 440},
    {NOTE_E5, NOTE_C4, 220}, {NOTE_G5, NOTE_E4, 220}, {NOTE_C5, NOTE_E4, 330}, {NOTE_D5, NOTE_F4, 110}, {NOTE_E5, NOTE_C4, 880},
    {NOTE_F5, NOTE_F4, 220}, {NOTE_F5, NOTE_A4, 220}, {NOTE_F5, NOTE_F4, 330}, {NOTE_F5, NOTE_A4, 110},
    {NOTE_F5, NOTE_A4, 220}, {NOTE_E5, NOTE_G4, 220}, {NOTE_E5, NOTE_C4, 220}, {NOTE_E5, NOTE_G4, 110}, {NOTE_E5, NOTE_C4, 110},
    {NOTE_G5, NOTE_B4, 220}, {NOTE_G5, NOTE_G4, 220}, {NOTE_F5, NOTE_G4, 220}, {NOTE_D5, NOTE_F4, 220}, {NOTE_C5, NOTE_C4, 880}
};

// 2. We Wish You a Merry Christmas
inline constexpr Note SONG_MERRY_XMAS[] = {
    {NOTE_G4, NOTE_G3, 260},
    {NOTE_C5, NOTE_C4, 260}, {NOTE_C5, NOTE_E4, 130}, {NOTE_D5, NOTE_F4, 130}, {NOTE_C5, NOTE_E4, 130}, {NOTE_B4, NOTE_D4, 130},
    {NOTE_A4, NOTE_F4, 260}, {NOTE_A4, NOTE_C4, 260}, {NOTE_A4, NOTE_F4, 260},
    {NOTE_D5, NOTE_D4, 260}, {NOTE_D5, NOTE_F4, 130}, {NOTE_E5, NOTE_G4, 130}, {NOTE_D5, NOTE_F4, 130}, {NOTE_C5, NOTE_E4, 130},
    {NOTE_B4, NOTE_G3, 260}, {NOTE_G4, NOTE_B3, 260}, {NOTE_G4, NOTE_G3, 260},
    {NOTE_E5, NOTE_C4, 260}, {NOTE_E5, NOTE_G4, 130}, {NOTE_F5, NOTE_A4, 130}, {NOTE_E5, NOTE_G4, 130}, {NOTE_D5, NOTE_F4, 130},
    {NOTE_C5, NOTE_E4, 260}, {NOTE_A4, NOTE_F4, 260}, {NOTE_G4, NOTE_E4, 130}, {NOTE_G4, NOTE_G3, 130},
    {NOTE_A4, NOTE_F4, 260}, {NOTE_D5, NOTE_F4, 260}, {NOTE_B4, NOTE_G3, 260}, {NOTE_C5, NOTE_C4, 520}
};

// 3. All I Want for Christmas Is You (8-Bit Chiptune Arrangement in G Major)
inline constexpr Note SONG_ALL_I_WANT[] = {
    // Twinkling bell intro riff (G -> C -> Cm)
    {NOTE_G4, NOTE_G3, 165}, {NOTE_B4, NOTE_G3, 165}, {NOTE_D5, NOTE_B3, 165}, {NOTE_FS5, NOTE_D4, 165},
    {NOTE_G5, NOTE_G3, 165}, {NOTE_FS5, NOTE_B3, 165}, {NOTE_E5, NOTE_D4, 165}, {NOTE_D5, NOTE_G3, 165},
    {NOTE_E5, NOTE_C4, 165}, {NOTE_D5, NOTE_C4, 165}, {NOTE_C5, NOTE_E4, 165}, {NOTE_D5, NOTE_G4, 165},
    {NOTE_DS5, NOTE_C4, 165}, {NOTE_D5, NOTE_DS4, 165}, {NOTE_C5, NOTE_G4, 165}, {NOTE_G4, NOTE_C4, 260},

    // "I don't want a lot for Christmas" (G)
    {NOTE_G4, NOTE_G3, 175}, {NOTE_B4, NOTE_G3, 175}, {NOTE_D5, NOTE_B3, 175}, {NOTE_FS5, NOTE_D4, 175},
    {NOTE_G5, NOTE_G3, 350}, {NOTE_FS5, NOTE_B3, 175}, {NOTE_E5, NOTE_D4, 175}, {NOTE_D5, NOTE_G3, 525},
    {NOTE_REST, NOTE_REST, 175},

    // "There is just one thing I need" (G/B -> C)
    {NOTE_A4, NOTE_B3, 175}, {NOTE_B4, NOTE_B3, 175}, {NOTE_D5, NOTE_D4, 175}, {NOTE_E5, NOTE_G4, 175},
    {NOTE_D5, NOTE_D4, 175}, {NOTE_B4, NOTE_B3, 175}, {NOTE_C5, NOTE_C4, 525},
    {NOTE_REST, NOTE_REST, 175},

    // "I don't care about the presents" (C)
    {NOTE_E5, NOTE_C4, 175}, {NOTE_E5, NOTE_C4, 175}, {NOTE_E5, NOTE_E4, 175}, {NOTE_D5, NOTE_G4, 175},
    {NOTE_C5, NOTE_C4, 175}, {NOTE_D5, NOTE_E4, 175}, {NOTE_E5, NOTE_G4, 350},

    // "Underneath the Christmas tree" (Cm - signature Eb/D#)
    {NOTE_DS5, NOTE_C4, 175}, {NOTE_D5, NOTE_DS4, 175}, {NOTE_C5, NOTE_G4, 175}, {NOTE_D5, NOTE_DS4, 175},
    {NOTE_DS5, NOTE_C4, 175}, {NOTE_D5, NOTE_DS4, 175}, {NOTE_C5, NOTE_G4, 525},
    {NOTE_REST, NOTE_REST, 175},

    // "I just want you for my own" (G)
    {NOTE_G4, NOTE_G3, 175}, {NOTE_B4, NOTE_G3, 175}, {NOTE_D5, NOTE_B3, 175}, {NOTE_FS5, NOTE_D4, 175},
    {NOTE_G5, NOTE_G3, 350}, {NOTE_FS5, NOTE_B3, 175}, {NOTE_E5, NOTE_D4, 175}, {NOTE_D5, NOTE_G3, 350},

    // "More than you could ever know" (B7)
    {NOTE_D5, NOTE_B3, 175}, {NOTE_E5, NOTE_B3, 175}, {NOTE_FS5, NOTE_DS4, 175}, {NOTE_G5, NOTE_FS4, 175},
    {NOTE_FS5, NOTE_DS4, 175}, {NOTE_E5, NOTE_B3, 175}, {NOTE_DS5, NOTE_B3, 525},
    {NOTE_REST, NOTE_REST, 175},

    // "Make my wish come true" (Em -> Cm)
    {NOTE_E5, NOTE_E4, 220}, {NOTE_FS5, NOTE_E4, 220}, {NOTE_G5, NOTE_G4, 220},
    {NOTE_FS5, NOTE_DS4, 220}, {NOTE_E5, NOTE_C4, 340}, {NOTE_DS5, NOTE_C4, 340},

    // "All I want for Christmas... is you!" (G/D -> E7 -> Am7 -> D7 -> G)
    {NOTE_B4, NOTE_D4, 175}, {NOTE_C5, NOTE_D4, 175}, {NOTE_D5, NOTE_G4, 175}, {NOTE_E5, NOTE_E4, 175},
    {NOTE_D5, NOTE_GS4, 240}, {NOTE_C5, NOTE_A3, 240}, {NOTE_A4, NOTE_A3, 350},
    {NOTE_REST, NOTE_REST, 175},
    {NOTE_A4, NOTE_D4, 240}, {NOTE_FS4, NOTE_D4, 240}, {NOTE_G4, NOTE_G3, 720}
};

// 4. Deck the Halls
inline constexpr Note SONG_DECK_THE_HALLS[] = {
    {NOTE_G5, NOTE_E4, 360}, {NOTE_F5, NOTE_D4, 120}, {NOTE_E5, NOTE_C4, 240}, {NOTE_D5, NOTE_G4, 240},
    {NOTE_C5, NOTE_E4, 240}, {NOTE_D5, NOTE_F4, 240}, {NOTE_E5, NOTE_G4, 240}, {NOTE_C5, NOTE_E4, 240},
    {NOTE_D5, NOTE_G4, 120}, {NOTE_E5, NOTE_G4, 120}, {NOTE_F5, NOTE_A4, 120}, {NOTE_D5, NOTE_B4, 120}, {NOTE_E5, NOTE_C5, 360}, {NOTE_D5, NOTE_G4, 120},
    {NOTE_C5, NOTE_E4, 240}, {NOTE_B4, NOTE_G4, 240}, {NOTE_C5, NOTE_C4, 480},
    {NOTE_G5, NOTE_E4, 360}, {NOTE_F5, NOTE_D4, 120}, {NOTE_E5, NOTE_C4, 240}, {NOTE_D5, NOTE_G4, 240},
    {NOTE_C5, NOTE_E4, 240}, {NOTE_D5, NOTE_F4, 240}, {NOTE_E5, NOTE_G4, 240}, {NOTE_C5, NOTE_E4, 240},
    {NOTE_D5, NOTE_G4, 120}, {NOTE_E5, NOTE_G4, 120}, {NOTE_F5, NOTE_A4, 120}, {NOTE_D5, NOTE_B4, 120}, {NOTE_E5, NOTE_C5, 360}, {NOTE_D5, NOTE_G4, 120},
    {NOTE_C5, NOTE_E4, 240}, {NOTE_B4, NOTE_G4, 240}, {NOTE_C5, NOTE_C4, 480}
};

inline constexpr Song SONGS[] = {
    {"JINGLE BELLS",    SONG_JINGLE_BELLS,   sizeof(SONG_JINGLE_BELLS) / sizeof(Note),   0},
    {"MERRY XMAS",      SONG_MERRY_XMAS,     sizeof(SONG_MERRY_XMAS) / sizeof(Note),     1},
    {"ALL I WANT",      SONG_ALL_I_WANT,     sizeof(SONG_ALL_I_WANT) / sizeof(Note),     2},
    {"DECK THE HALLS",  SONG_DECK_THE_HALLS, sizeof(SONG_DECK_THE_HALLS) / sizeof(Note), 3}
};

inline constexpr size_t SONG_COUNT = sizeof(SONGS) / sizeof(Song);
