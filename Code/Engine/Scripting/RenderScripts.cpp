#include "Scripting/ScriptContext.h"

extern "C" {
extern int expectedArgs;
struct Shadow;
struct Scale {
    float x, y, z;
    Scale(float x, float y, float z) : x(x), y(y), z(z) {}
};
struct AnimationLock { float time; bool locked; };
struct RenderNode;
typedef void (*NodeOperation)(RenderNode*, void*);
RenderNode* GetRenderNode(EntityView*);
void VisitNodes(RenderNode*, void*, NodeOperation);
void OverrideTransparent(RenderNode*, void*);
void ApplyAnimationLock(RenderNode*, void*);
extern const float zero;
void PopVector(ScriptArgs*, ScriptVector&);
void SetShadowScale(Shadow*, const Scale&);
Shadow* GetShadow(EntityView*);
void RestoreShadowScale(Shadow*);
void SetConstRegAlpha(EntityView*, int, float);

#ifdef RANGE_Script_SetR3MTConstRegAlpha
int Script_SetR3MTConstRegAlpha(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "SetR3MTConstRegAlpha", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    int index;
    float alpha;
    PopFloat(&args, alpha);
    PopInt(&args, index);
    PopEntityPointer(&args, entity);
    SetConstRegAlpha(entity, index, alpha);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_RestoreShadowScale
int Script_RestoreShadowScale(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "RestoreShadowScale_Script", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    Shadow* shadow = GetShadow(entity);
    if (shadow) RestoreShadowScale(shadow);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetR3MTOverrideTransparent
int Script_SetR3MTOverrideTransparent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SetR3MTOverrideTransparent", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    RenderNode* node = GetRenderNode(entity);
    if (!node) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    VisitNodes(node, 0, OverrideTransparent);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetR3MTLockAnimation
int Script_SetR3MTLockAnimation(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetR3MTLockAnimation", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    float time;
    PopFloat(&args, time);
    PopEntityPointer(&args, entity);
    RenderNode* node = GetRenderNode(entity);
    if (!node) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    AnimationLock change;
    change.locked = true;
    change.time = time;
    VisitNodes(node, &change, ApplyAnimationLock);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetR3MTUnlockAnimation
int Script_SetR3MTUnlockAnimation(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "SetR3MTUnlockAnimation", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    RenderNode* node = GetRenderNode(entity);
    if (!node) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    AnimationLock change;
    change.locked = false;
    change.time = zero;
    VisitNodes(node, &change, ApplyAnimationLock);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetShadowScale
int Script_SetShadowScale(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "SetShadowScale_Script", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    ScriptVector value;
    PopVector(&args, value);
    PopEntityPointer(&args, entity);
    Shadow* shadow = GetShadow(entity);
    if (shadow) {
        Scale scale(value.x, value.y, value.z);
        SetShadowScale(shadow, scale);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

void SetColorRegister(EntityView*, const Name&, bool, int, const ScriptVector&);

#ifdef RANGE_Script_SetR3MTColorReg
int Script_SetR3MTColorReg(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "SetR3MTColorReg", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    int index;
    ScriptVector color;
    PopVector(&args, color);
    PopInt(&args, index);
    PopEntityPointer(&args, entity);
    Name graph = {emptyName};
    SetColorRegister(entity, graph, false, index, color);
    ReleaseName(&graph);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetR3MTConstReg
int Script_SetR3MTConstReg(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "SetR3MTConstReg", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    int index;
    ScriptVector color;
    PopVector(&args, color);
    PopInt(&args, index);
    PopEntityPointer(&args, entity);
    Name graph = {emptyName};
    SetColorRegister(entity, graph, true, index, color);
    ReleaseName(&graph);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetR3MTColorRegOnSubGraph
int Script_SetR3MTColorRegOnSubGraph(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 4, "SetR3MTColorRegOnSubGraph", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    Name graph = {emptyName};
    int index;
    ScriptVector color;
    PopVector(&args, color);
    PopInt(&args, index);
    PopName(&args, graph);
    PopEntityPointer(&args, entity);
    SetColorRegister(entity, graph, false, index, color);
    ReleaseName(&graph);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetR3MTConstRegOnSubGraph
int Script_SetR3MTConstRegOnSubGraph(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 4, "SetR3MTConstRegOnSubGraph", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    EntityView* entity;
    Name graph = {emptyName};
    int index;
    ScriptVector color;
    PopVector(&args, color);
    PopInt(&args, index);
    PopName(&args, graph);
    PopEntityPointer(&args, entity);
    SetColorRegister(entity, graph, true, index, color);
    ReleaseName(&graph);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
