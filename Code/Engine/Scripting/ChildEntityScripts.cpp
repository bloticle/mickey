#include "Entities/ChildList.h"
#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;

#ifdef RANGE_Script_GetChildEntityByName
int Script_GetChildEntityByName(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "CC_GetChildEntityByName", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    Handle result;
    if (entity) {
        ChildList* children = GetChildren(entity);
        if (children) result = HandleFor(FindChild(children, name));
    }
    PushHandle(&args, result);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetChildEntityByIndex
int Script_GetChildEntityByIndex(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "CC_GetChildEntityByIndex", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    int index;
    PopInt(&args, index);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    Handle result;
    if (entity) {
        ChildList* children = GetChildren(entity);
        if (children) result = HandleFor(ChildAt(children, index));
    }
    PushHandle(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif
}
