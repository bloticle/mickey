#include "Scripting/ScriptArgs.h"
#include "Components/HealthComponent.h"

struct HealthReader : Unresolved<0x10, 0xA4, EntityView> {
    virtual int ReadInt(const Name*, int*, unsigned) = 0;
};
struct HealthTarget : Unresolved<0xA8, 0xE4, HealthReader> {
    virtual int WriteInt(const Name*, int, unsigned) = 0;
};

struct HealthSounds {
    wchar_t dry[18];
    wchar_t extraLife[23];
    wchar_t lostLife[24];
    wchar_t extraHealth[25];
    wchar_t nearDeath[20];
    wchar_t healthPip[27];
} __attribute__((aligned(4)));

extern "C" {
extern int expectedArgs;
extern QueryRegistry propertyRegistry;
extern HealthSounds healthSounds;
void PlaySound(const wchar_t*, EntityView*, int, int);

#ifdef RANGE_HealthSounds
// The animation update at 0x2E912C divides by this writable scale.
// Its storage shares an eight-byte linker boundary with the sound names.
float animationDivisor = 1.0f;
HealthSounds healthSounds = {
    L"Play_sfx_ammo_dry",
    L"Play_Mickey_Extra_Life",
    L"Play_Mickey_Losses_Life",
    L"Play_Mickey_Extra_Health",
    L"Play_sfx_near_death",
    L"Play_SFX_UI_HUD_Health_Pip"
};
#endif

inline HealthTarget* PopTarget(ScriptArgs& args, Handle& handle) {
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    return static_cast<HealthTarget*>(entity);
}

#ifdef RANGE_Script_Damage
typedef __vec2x32float__ Pair;
struct Vector { Pair xy, zw; } __attribute__((aligned(16)));
struct StimulusList {
    void* data;
    unsigned short count, capacity;
};
struct DamageStimulus {
    unsigned short type;
    unsigned instigator, activator;
    const void* dispatch;
    bool directHit, flag;
    Vector direction, center;
    StimulusList targets;
    Name alias;
    StimulusList types, amounts, effectiveAmounts;
};

extern const float zero;
extern const char emptyAlias[], stimulusTable[];
extern void* directory;
void AddStimulusType(DamageStimulus*, int, float);
void SetStimulusPosition(DamageStimulus*, const Vector&, int);
void SendEvent(void*, DamageStimulus*, int);
void ReleaseAmounts(StimulusList*, int);
void ReleaseTypes(StimulusList*, int);
void DestroyName(Name*, int);
void ReleaseTargets(StimulusList*, int);
void ReleaseEvent(DamageStimulus*, int);

inline void ClearList(StimulusList& list) {
    list.data = 0;
    list.count = 0;
    list.capacity = 0;
}

inline void ReleaseStimulus(DamageStimulus* event) {
    if (!event) return;
    ReleaseAmounts(&event->effectiveAmounts, -1);
    ReleaseAmounts(&event->amounts, -1);
    ReleaseTypes(&event->types, -1);
    DestroyName(&event->alias, -1);
    ReleaseTargets(&event->targets, -1);
    ReleaseEvent(event, 0);
}

inline void CheckDamageArgs(ScriptArgs& args, int count, const char* name,
                            const int& expected, const char* format) {
    if (Count(&args) != count) {
        Message storage;
        Message* message = &storage;
        const char* diagnosticFormat = format;
        InitMessage(message, message->text, sizeof(message->text), diagnosticFormat);
        Message& named = AddName(*message, name);
        Message& actual = AddNumber(named, Count(&args));
        Message& complete = AddNumber(actual, expected);
        ScriptError(&args, GetMessage(&complete));
        Message* cleanup = &storage;
        if (cleanup) ReleaseMessage(cleanup, 0);
    }
}

int Script_Damage(ScriptState* state) {
    ScriptArgs args = {state};
    CheckDamageArgs(args, 2, "Script_Damage", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle target;
    float amount;
    PopFloat(&args, amount);
    PopHandle(&args, target);
    DamageStimulus storage;
    DamageStimulus* event = &storage;
    event->type = 15;
    event->instigator = target.id;
    event->activator = 0;
    event->dispatch = stimulusTable;
    event->directHit = false;
    event->flag = false;
    event->direction.xy = (Pair)zero;
    Pair directionZW = (Pair)zero;
    event->direction.zw = directionZW;
    Pair centerXY = (Pair)zero;
    event->center.xy = centerXY;
    event->center.zw = (Pair)zero;
    ClearList(event->targets);
    event->alias.text = Intern(emptyAlias);
    ClearList(event->types);
    ClearList(event->amounts);
    ClearList(event->effectiveAmounts);
    AddStimulusType(event, 2, amount);
    Vector position;
    position.xy = (Pair)zero;
    position.zw = (Pair)zero;
    SetStimulusPosition(event, position, 0);
    SendEvent(directory, event, 0);
    ReleaseStimulus(event);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetHealth
int Script_SetHealth(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_SetHealth", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    int value;
    PopInt(&args, value);
    HealthTarget* target = PopTarget(args, handle);
    if (target)
        target->WriteInt(&propertyRegistry.health->fields[0], value, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_GetHealth
int Script_GetHealth(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetHealth", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    int value;
    HealthTarget* target = PopTarget(args, handle);
    target->ReadInt(&propertyRegistry.health->fields[0], &value, 0);
    PushInt(&args, value);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetLives
int Script_GetLives(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetLives", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    int value;
    HealthTarget* target = PopTarget(args, handle);
    target->ReadInt(&propertyRegistry.lives->fields[0], &value, 0);
    PushInt(&args, value);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SetLives
int Script_SetLives(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_SetLives", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    int value;
    PopInt(&args, value);
    HealthTarget* target = PopTarget(args, handle);
    target->WriteInt(&propertyRegistry.lives->fields[0], value, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AddLife
int Script_AddLife(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_AddLife", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    int value;
    HealthTarget* target = PopTarget(args, handle);
    target->ReadInt(&propertyRegistry.lives->fields[0], &value, 0);
    ++value;
    target->WriteInt(&propertyRegistry.lives->fields[0], value, 0);
    PlaySound(healthSounds.extraLife, target, 0, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SubtractLife
int Script_SubtractLife(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_SubtractLife", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    int value;
    HealthTarget* target = PopTarget(args, handle);
    target->ReadInt(&propertyRegistry.lives->fields[0], &value, 0);
    if (value > 0) --value;
    target->WriteInt(&propertyRegistry.lives->fields[0], value, 0);
    PlaySound(healthSounds.lostLife, target, 0, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
