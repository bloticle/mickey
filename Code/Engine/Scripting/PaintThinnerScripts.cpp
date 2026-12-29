#include "Scripting/ScriptArgs.h"
#include "Scripting/ScriptContext.h"

extern "C" {
extern int expectedArgs;
void PopVector(ScriptArgs*, ScriptVector&);
void ForceCoverage(EntityView*, const Handle&, bool painted, bool pop);

#ifdef RANGE_Script_ForcePainted
int Script_ForcePainted(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, "ForcePainted", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    Handle owner;
    Handle source;
    int count = Count(&args);
    if (count > 1) PopHandle(&args, source);
    if (count > 0) PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (entity) ForceCoverage(entity, source, true, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ForceSketched
int Script_ForceSketched(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, "ForceSketched", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    Handle owner;
    Handle source;
    int count = Count(&args);
    if (count > 1) PopHandle(&args, source);
    if (count > 0) PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (entity) ForceCoverage(entity, source, false, false);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ForcePaintedPop
int Script_ForcePaintedPop(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, "ForcePaintedPop", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    EntityView* entity = 0;
    Handle source;
    int count = Count(&args);
    if (count > 1) PopHandle(&args, source);
    if (count > 0) {
        entity = 0;
        PopEntityPointer(&args, entity);
    }
    if (entity) ForceCoverage(entity, source, true, true);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ForceSketchedPop
int Script_ForceSketchedPop(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, "ForceSketchedPop", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    EntityView* entity = 0;
    Handle source;
    int count = Count(&args);
    if (count > 1) PopHandle(&args, source);
    if (count > 0) {
        entity = 0;
        PopEntityPointer(&args, entity);
    }
    if (entity) ForceCoverage(entity, source, false, true);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

// These Wii callbacks consume the script arguments without issuing a CSG operation.

#ifdef RANGE_Script_CSGOnPhantom
int Script_CSGOnPhantom(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "CSGOnPhantom", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle phantom;
    bool enabled;
    PopHandle(&args, phantom);
    PopBool(&args, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_CSGOperation
int Script_CSGOperation(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 5, "CSGOperation", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    ScriptVector position;
    float radius;
    int operation;
    bool enabled;
    ScriptVector direction;
    PopVector(&args, direction);
    PopInt(&args, operation);
    PopFloat(&args, radius);
    PopBool(&args, enabled);
    PopVector(&args, position);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}

// Standalone comparisons for the explosion callbacks and their collision query.
#ifdef DRAFT_TestThinnerSphere
struct CastOptions {
    bool flags[5];
    unsigned ignored;
};
struct SphereContact {
    char unknown[0x30];
} __attribute__((aligned(16)));

extern "C" {
bool QuerySphere(const ScriptVector&, float, SphereContact*, unsigned, bool, CastOptions*, int);

bool TestThinnerSphere(const ScriptVector& center, float radius) {
    CastOptions options;
    options.flags[0] = true;
    options.flags[1] = true;
    options.flags[2] = true;
    options.flags[3] = false;
    options.flags[4] = false;
    options.ignored = 0;
    SphereContact contact;
    return QuerySphere(center, radius, &contact, 0x600003, true, &options, 0);
}
}
#endif

#if defined(DRAFT_Script_PaintExplode) || defined(DRAFT_Script_ThinnerExplode)
typedef __vec2x32float__ Pair;
struct PaintVector { Pair xy, zw; } __attribute__((aligned(16)));
struct PaintConstants {
    float zero;
    char unknown04[0x38];
    float one;
    char unknown40[12];
    float minimum, maximum;
    char unknown54[0xdc];
    float radiusScale;
};
struct PaintSetting {
    char unknown[24];
    int value;
};

extern "C" {
extern const PaintConstants constants;
extern void* settings;
bool TestThinnerSphere(const ScriptVector&, float);
PaintSetting* GetSetting(void*, const char*, const char*, float, float);
void Explode(bool, const ScriptVector&, const PaintVector&, EntityView*, int, bool, bool, int, float, float, int, Name*);

inline bool IsPersistent(const PaintConstants& values) {
    PaintSetting* setting = GetSetting(settings, "CsgPaintThinnerPersistentScriptOperation",
                                  "false", values.minimum, values.maximum);
    return setting->value != 0;
}

#ifdef DRAFT_Script_PaintExplode
int Script_PaintExplode(ScriptState* state) {
    const PaintConstants& values = constants;
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 2, "PaintExplode", expectedArgs,
                     "Wrong number of arguments passed to %s - got %d, expected %d");
    float radius;
    ScriptVector center;
    PopFloat(&args, radius);
    PopVector(&args, center);
    PaintVector direction = {(Pair)values.zero, (Pair)values.zero};
    bool persistent = IsPersistent(values);
    Name name = {Intern("")};
    Explode(true, center, direction, 0, 0, true, persistent, 0, values.one, radius, 0, &name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef DRAFT_Script_ThinnerExplode
int Script_ThinnerExplode(ScriptState* state) {
    const PaintConstants& values = constants;
    ScriptArgs args = {state};
    unsigned supplied = Count(&args);
    if (supplied < 4) {
        Message storage;
        Message* message = &storage;
        InitMessage(message, message->text, sizeof(message->text),
                    "Too few arguments passed to %s - got %d, needed %d");
        Message& named = AddName(*message, "ThinnerExplode");
        Message& actual = AddUnsigned(named, supplied);
        Message& complete = AddNumber(actual, expectedArgs);
        ScriptError(&args, GetMessage(&complete));
        Message* cleanup = &storage;
        if (cleanup) ReleaseMessage(cleanup, 0);
    }
    ScriptVector center;
    float radius = values.zero;
    Handle source;
    bool check = false;
    float strength = values.one;
    int count = Count(&args);
    if (count > 4) {
        strength = values.one;
        PopFloat(&args, strength);
    }
    if (count > 3) {
        check = false;
        PopBool(&args, check);
    }
    if (count > 2) PopHandle(&args, source);
    if (count > 1) {
        radius = values.zero;
        PopFloat(&args, radius);
    }
    if (count > 0) PopVector(&args, center);
    if (check && !TestThinnerSphere(center, values.radiusScale * radius)) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PaintVector direction = {(Pair)values.zero, (Pair)values.zero};
    World* registry = world;
    EntityView* entity = source.id == 0 ? 0 : Resolve(registry, source);
    bool persistent = IsPersistent(values);
    Name name = {Intern("")};
    Explode(false, center, direction, entity, 0, true, persistent, 0, strength, radius, 0, &name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
#endif
