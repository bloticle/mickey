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

int PostEvent(const char*, EntityView*, int, int);
void SetParameter(const Name&, EntityView*, float, int, int);
void SetSwitch(const Name&, const Name&, EntityView*);
void SetState(const Name&, const Name&);

#ifdef RANGE_Script_AudioPostEventOn
int Script_AudioPostEventOn(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "AudioPostEventOn", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name event = {emptyName};
    PopName(&args, event);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseName(&event);
        ReleaseArgs(&args, -1);
        return 0;
    }
    PushInt(&args, PostEvent(event.text, entity, 0, 0));
    ReleaseName(&event);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AudioSetParameter
int Script_AudioSetParameter(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "AudioSetParameter", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name parameter = {emptyName};
    float value;
    PopFloat(&args, value);
    PopName(&args, parameter);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    RetainName(&parameter);
    Name copy = parameter;
    SetParameter(copy, entity, value, 0, 0);
    ReleaseName(&copy);
    ReleaseName(&parameter);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AudioSetSwitch
int Script_AudioSetSwitch(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "AudioSetSwitch", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name group = {emptyName};
    Name value = {emptyName};
    PopName(&args, value);
    PopName(&args, group);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    RetainName(&group);
    Name groupCopy = group;
    RetainName(&value);
    Name valueCopy = value;
    SetSwitch(groupCopy, valueCopy, entity);
    ReleaseName(&valueCopy);
    ReleaseName(&groupCopy);
    ReleaseName(&value);
    ReleaseName(&group);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AudioSetState
int Script_AudioSetState(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "AudioSetState", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name group = {emptyName};
    Name value = {emptyName};
    PopName(&args, value);
    PopName(&args, group);
    PopHandle(&args, owner);
    RetainName(&group);
    Name groupCopy = group;
    RetainName(&value);
    Name valueCopy = value;
    SetState(groupCopy, valueCopy);
    ReleaseName(&valueCopy);
    ReleaseName(&groupCopy);
    ReleaseName(&value);
    ReleaseName(&group);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
