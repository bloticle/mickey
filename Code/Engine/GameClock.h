#pragma once

// The scripting and entity APIs share the same Wii clock. Scripts always
// read the scaled fields, while entities choose their time domain.
struct GameClock {
    char unknown00[0x10];
    double elapsed, scaledElapsed;
    char unknown20[0x20];
    float delta, scaledDelta;
    char unknown48[0x10];
    float timeScale;
    char unknown5C[8];
    bool flag64;
    char unknown65;
    bool paused;
};

extern "C" GameClock* gameClock;
