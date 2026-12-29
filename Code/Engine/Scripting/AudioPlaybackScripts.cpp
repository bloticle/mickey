#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
void StopPlaying(int);
void StopPlayingOn(EntityView*);
void StopPlayingAll();
void StartSound(EntityView*);
void StopSound(EntityView*);

#ifdef RANGE_Script_MultiPosSoundStart
int Script_MultiPosSoundStart(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "MultiPosSoundStart", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    StartSound(entity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_MultiPosSoundStop
int Script_MultiPosSoundStop(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "MultiPosSoundStop", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    StopSound(entity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AudioStopPlaying
int Script_AudioStopPlaying(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "AudioStopPlaying", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    int playback;
    PopInt(&args, playback);
    StopPlaying(playback);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AudioStopPlayingOn
int Script_AudioStopPlayingOn(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "AudioStopPlayingOn", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    StopPlayingOn(entity);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AudioStopPlayingAll
int Script_AudioStopPlayingAll(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "AudioStopPlayingAll", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    StopPlayingAll();
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

void StartEmitterByName(EntityView*, const Name&, bool);
void StopEmitterByName(EntityView*, const Name&, bool);

#ifdef RANGE_Script_StartEmitterByName
int Script_StartEmitterByName(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_StartEmitterByName", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    StartEmitterByName(entity, name, false);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StopEmitterByName
int Script_StopEmitterByName(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_StopEmitterByName", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    StopEmitterByName(entity, name, true);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
