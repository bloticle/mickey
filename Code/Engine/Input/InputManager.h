#pragma once
#include "Name.h"

struct MotionManager;
struct Binding {
    int player, flags, mapping;
    Name name;
    bool inverted, held;
};
struct InputEvent {
    Name action;
    int type;
    Binding bindings[6];
    int count;
    float minimum, maximum, exponent;
    int mapping;
};
struct Action;
struct Listener {
    virtual bool Invoke(Action*, const Name&, float, float) = 0;
    virtual void Enter(const Name&, const Name&) = 0;
    virtual void Leave(const Name&, const Name&) = 0;
};
struct Action {
    Name name;
    Listener** listeners;
    unsigned short count, capacity;
    InputEvent** events;
    unsigned short eventCount, eventCapacity;
};
struct FeedbackChannel {
    const void* table;
    Name names[3];
    char unknown10[8];
    unsigned state;
    char unknown1C[8];
    void Init(const void* dispatch, const char* text) {
        table = dispatch;
        names[0].text = text;
        names[1].text = text;
        names[2].text = text;
        state = 0;
    }
};
struct PlayerFeedback {
    float remaining;
    unsigned first, size, unknown0C, unknown10;
    bool enabled, active;
    FeedbackChannel channels[2];
};
struct Keyboard {
    char unknown00[0x21];
    unsigned char current[32], previous[32];
};
struct Control {
    char unknown00;
    bool down;
    char unknown02;
    bool previous;
    char unknown04[12];
    float time;
};
struct DeviceInfo {
    char unknown00[12];
    unsigned player;
    int type;
};
struct Controller {
    char unknown00[8];
    DeviceInfo* info;
    int status;
    char unknown10[0x1C];
    unsigned controlCount;
};
extern "C" const float inactive;
struct AnalogDevice {
    char unknown00[0x80];
    Control controls[8];
    void Reset(int index) { if (index < 8) controls[index].time = inactive; }
};
struct Devices {
    char unknown00[0x3C];
    Keyboard* keyboard;
    AnalogDevice* analog;
    Controller* controllers[4];
    Controller* Get(unsigned i) { return i < 4 ? controllers[i] : 0; }
    Controller* Find(unsigned player) {
        for (int i = 0; i < 4; ++i) {
            Controller* c = controllers[i];
            if (c && player == c->info->player && c->info->type == 0) return c;
        }
        return 0;
    }
};
struct Player { Binding channels[2]; };
struct InputManager {
    Player players[4];
    int flags[2];
    Action** contexts;
    unsigned short count, capacity;
    Name context, pending;
    PlayerFeedback* actions;
    char unknownBC[12];
    Devices* devices;
    char unknownCC[4];
    bool feedback, overrideFeedback;
};
