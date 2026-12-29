#include "Input/InputManager.h"

struct FeedbackArray {
    PlayerFeedback* data;
    unsigned short count, capacity;
};
extern "C" {
Devices* GetDevices(InputManager*);
int GetControl(InputManager*, int);
bool PlayerRange(InputManager*, int, int, int&, int&);
bool ReadButtonDown(InputManager*, Controller*, int);
bool ReadButtonUp(InputManager*, Controller*, int);
PlayerFeedback* InitFeedback(PlayerFeedback*);
PlayerFeedback* ConstructFeedback(unsigned, PlayerFeedback*);
void DestroyName(Name*, int);
void DestroyChannelBase(FeedbackChannel*, int);
void Free(void*);
FeedbackChannel* DestroyChannel(FeedbackChannel*, int);
PlayerFeedback* InsertFeedback(char*, PlayerFeedback*, unsigned, unsigned, unsigned*);
PlayerFeedback* AllocateFeedback(char*, unsigned, unsigned*);
void InitArray(Binding*, Binding* (*)(Binding*), void (*)(Binding*, int), unsigned, unsigned);
Binding* InitBinding(Binding*);
void DestroyBinding(Binding*, int);

#ifdef RANGE_WiiInitInputEvent
InputEvent* InitInputEvent(InputEvent* self, Name& key, int type, float min, float max, float exponent, int mapping) {
    RetainName(&key);
    self->action = key;
    self->type = type;
    InitArray(self->bindings, InitBinding, DestroyBinding, sizeof(Binding), 6);
    self->count = 0;
    self->minimum = min;
    self->maximum = max;
    self->exponent = exponent;
    self->mapping = mapping;
    return self;
}
#endif

#ifdef RANGE_WiiDestroyFeedback
void DestroyFeedback(void*, PlayerFeedback* data) {
    if (data) {
        DestroyChannel(&data->channels[1], -1);
        DestroyChannel(&data->channels[0], -1);
    }
}
#endif

#ifdef RANGE_WiiDestroyChannel
FeedbackChannel* DestroyChannel(FeedbackChannel* self, int release) {
    if (self) {
        Name* names = self->names;
        if (names) {
            DestroyName(&names[2], -1);
            DestroyName(&names[1], -1);
            DestroyName(&names[0], -1);
        }
        DestroyChannelBase(self, 0);
        if (release > 0) Free(self);
    }
    return self;
}
#endif

#ifdef RANGE_WiiGrowFeedback
void GrowFeedback(FeedbackArray* list, int amount) {
    if (amount > 0) {
        unsigned short capacity = list->capacity + (unsigned short)amount;
        if (list->data) {
            unsigned tag = 0;
            char allocator __attribute__((aligned(4))) = 0;
            list->data = InsertFeedback(&allocator, list->data, list->count, capacity, &tag);
        } else {
            unsigned tag = 0;
            char allocator __attribute__((aligned(4))) = 0;
            list->data = AllocateFeedback(&allocator, sizeof(PlayerFeedback) * capacity, &tag);
        }
        list->capacity = capacity;
    }
}
#endif

#ifdef RANGE_WiiAddNamedBinding
void AddNamedBinding(InputEvent* self, int player, Name& key, int flags, int mapping) {
    self->bindings[self->count].flags = flags;
    self->bindings[self->count].player = player;
    self->bindings[self->count].mapping = mapping;
    CopyInternedName(&self->bindings[self->count].name, key);
    self->bindings[self->count].held = false;
    ++self->count;
}
#endif

#ifdef RANGE_WiiInitFeedbackArray
void InitFeedbackArray(void*, PlayerFeedback* start, int count) {
    PlayerFeedback* data = start;
    for (int i = 0; i < count; ++i) {
        PlayerFeedback* slot = ConstructFeedback(sizeof(PlayerFeedback), data);
        if (slot) InitFeedback(slot);
        ++data;
    }
}
#endif

#ifdef RANGE_WiiButtonDown
bool ButtonDown(InputManager* self, int flags, int player) {
    if (flags & 0x04000000) {
        int key = flags & 0xFAFFFFFF;
        Keyboard* keyboard = GetDevices(self)->keyboard;
        if (keyboard) {
            if (!key) return false;
            int index = key >> 3;
            int shift = key & 7;
            if (((keyboard->current[index] >> shift) & 1) &&
                !((keyboard->previous[index] >> shift) & 1)) return true;
            return false;
        }
        return false;
    } else if (flags & 0x08000000) {
        if (flags & 0x01000000) {
            AnalogDevice* device = GetDevices(self)->analog;
            if (device) {
                int index = GetControl(self, flags);
                if (index >= 8) return false;
                return device->controls[index].down && !device->controls[index].previous;
            }
        }
    } else if ((flags & 0x20000000) || (flags & 0x10000000) || (flags & 0x40000000)) {
        int start, end;
        if (PlayerRange(self, flags, player, start, end)) {
            for (int i = start; i < end; ++i) {
                Controller* controller = GetDevices(self)->Get(i);
                if (controller && ReadButtonDown(self, controller, flags)) return true;
            }
        }
    }
    return false;
}
#endif

#ifdef RANGE_WiiButtonReleased
bool ButtonReleased(InputManager* self, int flags, int player) {
    if (flags & 0x04000000) {
        int key = flags & 0xFAFFFFFF;
        Keyboard* keyboard = GetDevices(self)->keyboard;
        if (keyboard) {
            if (!key) return false;
            int index = key >> 3;
            int shift = key & 7;
            if (!((keyboard->current[index] >> shift) & 1) &&
                ((keyboard->previous[index] >> shift) & 1)) return true;
            return false;
        }
    } else if (flags & 0x08000000) {
        if (flags & 0x01000000) {
            AnalogDevice* device = GetDevices(self)->analog;
            if (device) {
                int index = GetControl(self, flags);
                if (index >= 8) return false;
                return !device->controls[index].down && device->controls[index].previous;
            }
        }
    } else if ((flags & 0x20000000) || (flags & 0x10000000) || (flags & 0x40000000)) {
        int start, end;
        if (PlayerRange(self, flags, player, start, end)) {
            for (int i = start; i < end; ++i) {
                Controller* controller = GetDevices(self)->Get(i);
                if (controller && ReadButtonUp(self, controller, flags)) return true;
            }
        }
    }
    return false;
}
#endif

#ifdef RANGE_WiiGetControl
int GetControl(InputManager*, int flags) {
    switch (flags) {
    case 0x09000001: // MouseLButton
        return 0;
    case 0x09000002: // MouseMButton
        return 2;
    case 0x09000003: // MouseRButton
        return 1;
    case 0x0A000007: // MouseAxisDeltaX
    case 0x0A000010: // MouseAxisPosX
        return 0;
    case 0x0A000008: // MouseAxisDeltaY
    case 0x0A000011: // MouseAxisPosY
        return 1;
    case 0x0A000006: // MouseAxisWheel
    case 0x0A000009: // MouseAxisDeltaWheel
        return 2;
    case 0x11000001: // Gamecube_DPadUp
    case 0x21000001: // Wii_DPadUp
    case 0x41000001: // Gamepad_LPadUp
        return 0;
    case 0x11000002: // Gamecube_DPadDown
    case 0x21000002: // Wii_DPadDown
    case 0x41000002: // Gamepad_LPadDown
        return 1;
    case 0x11000003: // Gamecube_DPadLeft
    case 0x21000003: // Wii_DPadLeft
    case 0x41000003: // Gamepad_LPadLeft
        return 2;
    case 0x11000004: // Gamecube_DPadRight
    case 0x21000004: // Wii_DPadRight
    case 0x41000004: // Gamepad_LPadRight
        return 3;
    case 0x11000007: // Gamecube_A
    case 0x21000005: // Wii_A
    case 0x41000006: // Gamepad_RPadDown
        return 9;
    case 0x11000008: // Gamecube_B
    case 0x21000011: // Wii_Two
    case 0x41000007: // Gamepad_RPadLeft
        return 10;
    case 0x11000009: // Gamecube_X
    case 0x21000006: // Wii_B
    case 0x41000008: // Gamepad_RPadRight
        return 11;
    case 0x11000010: // Gamecube_Y
    case 0x21000010: // Wii_One
    case 0x41000005: // Gamepad_RPadUp
        return 8;
    case 0x11000011: // Gamecube_Start
    case 0x21000007: // Wii_Plus
    case 0x41000015: // Gamepad_Start
        return 14;
    case 0x11000012: // Gamecube_Z
    case 0x21000008: // Wii_Minus
    case 0x41000016: // Gamepad_Select
        return 15;
    case 0x41000009: // Gamepad_L1
        return 4;
    case 0x41000011: // Gamepad_R1
        return 6;
    case 0x11000005: // Gamecube_LTrigger
    case 0x21000012: // Wii_C
    case 0x41000010: // Gamepad_L2
        return 5;
    case 0x11000006: // Gamecube_RTrigger
    case 0x21000013: // Wii_Z
    case 0x41000012: // Gamepad_R2
        return 7;
    case 0x12000013: // Gamecube_Axis_LeftH
    case 0x22000014: // Wii_Nunchuk_AxisH
    case 0x42000017: // Gamepad_Axis_LeftH
        return 0;
    case 0x12000014: // Gamecube_Axis_LeftV
    case 0x22000015: // Wii_Nunchuk_AxisV
    case 0x42000018: // Gamepad_Axis_LeftV
        return 1;
    case 0x12000015: // Gamecube_Axis_RightH
    case 0x42000019: // Gamepad_Axis_RightH
        return 2;
    case 0x12000016: // Gamecube_Axis_RightV
    case 0x42000020: // Gamepad_Axis_RightV
        return 3;
    case 0x21000009: // Wii_Home
    case 0x41000013: // Gamepad_A
        return 12;
    case 0x41000014: // Gamepad_B
        return 13;
    default: return flags;
    }
}
#endif
}
