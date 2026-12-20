#include "GameClock.h"
#include "Entities/EntityHandle.h"

struct Timer {
    const void* dispatch;
    unsigned reserved;
    Ticks stamp;
};

extern "C" {
extern const float zero, one;
extern const double zeroSeconds;
extern const char timerTable[];
Ticks OSGetTime();
Ticks CurrentTime();
unsigned Frequency();
float Seconds(const GameClock*, Ticks);
double PreciseSeconds(const GameClock*, Ticks);
Ticks ToTicks(const GameClock*, float);
void ResetClock(GameClock*);

#ifdef RANGE_ClockReset
__declspec(noinline) void ResetClock(GameClock* clock) {
    clock->start = CurrentTime();
    clock->frequency = Frequency();
    clock->divisionThreshold = clock->frequency * 5;
    clock->frame = 0;
    clock->scaledDelta = zero;
    clock->delta = zero;
    clock->realDelta = zero;
    clock->gameTicks = clock->start;
    clock->scaledTicks = clock->start;
    clock->lastSample = clock->start;
    clock->scaledElapsed = zeroSeconds;
    clock->elapsed = zeroSeconds;
    clock->realElapsed = zeroSeconds;
    clock->inverseDelta = zero;
}
void InitClock(GameClock* clock) {
    clock->frameRate = 0;
    clock->timeScale = one;
    clock->stepping = false;
    clock->advanceFrame = false;
    clock->paused = false;
    ResetClock(clock);
}
#endif

#ifdef RANGE_ClockUpdate
void UpdateClock(GameClock* clock) {
    unsigned long long now = CurrentTime();
    unsigned long long previous = clock->lastSample;
    if (clock->paused || (clock->stepping == 1 && !clock->advanceFrame)) {
        clock->scaledDelta = zero;
        clock->delta = zero;
    } else {
        bool singleStep = clock->stepping && !clock->frameRate;
        unsigned rate = singleStep ? 30 : clock->frameRate;
        clock->advanceFrame = false;
        unsigned long long limit;
        unsigned long long sample = now;
        if (rate) {
            limit = previous + clock->frequency / rate;
            if (now > limit) sample = limit;
        }
        unsigned long long delta = sample - previous;
        unsigned long long scaled = (unsigned long long)((float)delta * clock->timeScale);
        float dt = Seconds(clock, delta);
        clock->scaledDelta = Seconds(clock, scaled);
        clock->delta = dt;
        clock->scaledElapsed += clock->scaledDelta;
        clock->elapsed += clock->delta;
        clock->scaledTicks += scaled;
        clock->gameTicks += delta;
        clock->inverseDelta = one / dt;
    }
    clock->realDelta = Seconds(clock, now - previous);
    clock->realElapsed += clock->realDelta;
    clock->lastSample = now;
    ++clock->frame;
}
#endif

#ifdef RANGE_ClockConversions
// Avoid a 64-bit divide for intervals of a few seconds or less.
inline int WholeSeconds(const GameClock* clock, Ticks& ticks) {
    int seconds = 0;
    if (ticks >= 0) {
        if (ticks > clock->divisionThreshold) {
            Ticks whole = ticks / clock->frequency;
            seconds = (int)whole;
            ticks -= whole * clock->frequency;
        } else {
            while (ticks > clock->frequency) {
                ticks -= clock->frequency;
                ++seconds;
            }
        }
    } else {
        if (ticks < -clock->divisionThreshold) {
            Ticks whole = ticks / clock->frequency;
            seconds = (int)whole;
            ticks -= whole * clock->frequency;
        } else {
            const unsigned hz = clock->frequency;
            while (ticks < -(int)hz) {
                ticks += clock->frequency;
                --seconds;
            }
        }
    }
    return seconds;
}
float Seconds(const GameClock* clock, Ticks ticks) {
    int seconds = WholeSeconds(clock, ticks);
    return (float)ticks / clock->frequency + seconds;
}
#pragma use_lmw_stmw on
double PreciseSeconds(const GameClock* clock, Ticks ticks) {
    int seconds = WholeSeconds(clock, ticks);
    return (double)ticks / clock->frequency + seconds;
}
#pragma use_lmw_stmw off
Ticks ToTicks(const GameClock* clock, float seconds) {
    return (Ticks)(seconds * clock->frequency);
}
#endif

#ifdef RANGE_ClockControls
void ToggleStepping(GameClock* clock) { clock->stepping = !clock->stepping; }
void StepFrame(GameClock* clock) { clock->stepping = true; clock->advanceFrame = true; }
void SetPaused(GameClock* clock, bool paused) { clock->paused = paused; }
bool IsPaused(GameClock* clock) { return clock->paused; }
bool IsStepping(GameClock* clock) { return clock->stepping; }
Ticks CurrentTime() { return OSGetTime(); }
// The Wii time base runs at one quarter of the bus clock.
unsigned Frequency() { return *reinterpret_cast<volatile unsigned*>(0x800000F8) / 4; }
#endif

#ifdef RANGE_ClockTimers
Timer* InitTimer(Timer* timer) {
    timer->dispatch = timerTable;
    timer->stamp = 0;
    return timer;
}
float Difference(Timer* timer, const Timer& other) {
    return Seconds(gameClock, timer->stamp - other.stamp);
}

inline void SetTimer(Timer* timer, Ticks base, float offset) {
    timer->stamp = base;
    if (offset > zero) timer->stamp += ToTicks(gameClock, offset);
    if (!timer->stamp) timer->stamp = 1;
}

void SetScaledTimer(Timer* timer, float offset) {
    SetTimer(timer, gameClock->scaledTicks, offset);
}
float ScaledAge(Timer* timer) {
    return Seconds(gameClock, gameClock->scaledTicks - timer->stamp);
}
void SetGameTimer(Timer* timer, float offset) {
    SetTimer(timer, gameClock->gameTicks, offset);
}
float GameAge(Timer* timer) {
    return Seconds(gameClock, gameClock->gameTicks - timer->stamp);
}
void SetRealTimer(Timer* timer, float offset) {
    SetTimer(timer, CurrentTime(), offset);
}
float RealAge(Timer* timer) {
    GameClock* clock = gameClock;
    return Seconds(clock, CurrentTime() - timer->stamp);
}
double PreciseAge(Timer* timer) {
    GameClock* clock = gameClock;
    return PreciseSeconds(clock, CurrentTime() - timer->stamp);
}
#endif

#ifdef RANGE_WorldTimeScale
struct StepSettings {
    char unknown00[0x38];
    float step;
};
struct SimulationWorld : World {
    char unknown6C[0x2C];
    StepSettings* settings;
};

void SetTimeScale(World*, float scale) {
    gameClock->timeScale = scale;
    unsigned rate = gameClock->frameRate;
    if (rate)
        static_cast<SimulationWorld*>(world)->settings->step = scale / rate;
}
#endif
}
