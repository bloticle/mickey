#include "Scripting/ScriptContext.h"

// The Wii callbacks validate and consume arguments without changing render state.
extern "C" {
extern int expectedArgs;
void PopVector(ScriptArgs*, ScriptVector&);

inline void CheckArguments(ScriptArgs& args, int count, const char* name) {
    CheckCount(args, count, name, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}
inline int Finish(ScriptArgs& args, int results) {
    ReleaseArgs(&args, -1);
    return results;
}

#ifdef RANGE_Script_BeginFogChanges
int Script_BeginFogChanges(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "Script_BeginFogChanges");
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_SetFogEnable
int Script_SetFogEnable(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_SetFogEnable");
    bool value;
    PopBool(&args, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_SetFogColor
int Script_SetFogColor(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_SetFogColor");
    ScriptVector value;
    PopVector(&args, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_SetFogStart
int Script_SetFogStart(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_SetFogStart");
    float value;
    PopFloat(&args, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_SetFogEnd
int Script_SetFogEnd(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_SetFogEnd");
    float value;
    PopFloat(&args, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_SetFogType
int Script_SetFogType(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_SetFogType");
    int value;
    PopInt(&args, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_EndFogChanges
int Script_EndFogChanges(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_EndFogChanges");
    float value;
    PopFloat(&args, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_ActivateFog
int Script_ActivateFog(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_ActivateFog");
    EntityView* value;
    PopEntityPointer(&args, value);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_ActivateBloom
int Script_ActivateBloom(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_ActivateBloom");
    EntityView* value;
    PopEntityPointer(&args, value);
    return Finish(args, 0);
}
#endif
}
