#pragma once

typedef long long Ticks;

struct GameClock {
    Ticks start;
    unsigned frequency;
    int divisionThreshold;
    double elapsed, scaledElapsed, realElapsed;
    Ticks gameTicks, scaledTicks, lastSample;
    float delta, scaledDelta, realDelta;
    unsigned unknown4C;
    Ticks frame;
    float timeScale, inverseDelta;
    unsigned frameRate;
    bool stepping, advanceFrame, paused;
};

extern "C" {
extern GameClock* gameClock;
void SetPaused(GameClock*, bool);
bool IsPaused(GameClock*);
bool IsStepping(GameClock*);
}
