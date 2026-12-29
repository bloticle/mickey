#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptArgs.h"

namespace {
struct Point { float x, y, z; };
struct Rotation { float w, x, y, z; };
struct Transform {
    Point translation;
    Rotation rotation;
    float scale;
};
struct Sequence {
    char unknown00[0x1c];
    float duration;
};
struct SequenceRef { Sequence* data; };

struct AnimationManager {
    char unknown00[0x7c];
    char sequences[1];
};
struct Animation {
    char unknown00[0x1c];
    JPSGeneralEntity* owner;
    char unknown20[0x10];
    float rotation[3][3];
    Point translation;
    float scale;
    char unknown64[0x10];
    AnimationManager* manager;
    char unknown78[0x1c];
    bool idle;
};
struct Physics {
    char unknown00[0x70];
    bool pending;
};
}

extern "C" {
extern const float minimum;
extern const float zero;
extern const unsigned invalidID;
extern int expectedArgs;

void PlaySequenceAtTime(Animation*, const Name&, bool, float, float, unsigned&, bool);
void StopEntitySounds(EntityView*);
unsigned GetSequenceID(AnimationManager*, const char*);
void InitSequence(SequenceRef*, Sequence*);
int FindSequence(void*, unsigned, SequenceRef*);
Sequence* GetSequence(SequenceRef*);
void ReleaseSequence(SequenceRef*, int);
float GetSequenceDuration(Animation*, const Name&);
Physics* GetPhysics(EntityView*);
Animation* GetAnimation(EntityView*);
void PushFloat(ScriptArgs*, float);

#ifdef RANGE_SetAnimationTranslation
void SetAnimationTranslation(Animation* animation, const Point& translation) {
    animation->translation = translation;
}
#endif

#ifdef RANGE_SetAnimationScale
void SetAnimationScale(Animation* animation, float scale) {
    animation->scale = __fabs(scale);
}
#endif

#ifdef RANGE_TransformHasTranslation
bool TransformHasTranslation(const Transform* transform) {
    return minimum != transform->translation.x;
}
#endif

#ifdef RANGE_SetTransformRotation
void SetTransformRotation(Transform* transform, const Rotation& rotation) {
    transform->rotation = rotation;
}
#endif

#ifdef RANGE_TransformHasRotation
bool TransformHasRotation(const Transform* transform) {
    float x = transform->rotation.x;
    return minimum != x;
}
#endif

#ifdef RANGE_TransformHasScale
bool TransformHasScale(const Transform* transform) {
    return minimum != transform->scale;
}
#endif

#ifdef RANGE_SetAnimationTransform
Transform* SetAnimationTransform(Transform* transform, const Point& translation, const Rotation& rotation, float scale) {
    transform->translation = translation;
    transform->rotation = rotation;
    transform->scale = scale;
    return transform;
}
#endif

#ifdef RANGE_PlayAnimationSequence
void PlayAnimationSequence(Animation* animation, const Name& name, bool loop, float duration, float offset, bool reset) {
    unsigned start = 0;
    PlaySequenceAtTime(animation, name, loop, duration, offset, start, reset);
}
#endif

#ifdef RANGE_StopAnimationSounds
void StopAnimationSounds(Animation* animation) {
    StopEntitySounds(animation->owner);
}
#endif

#ifdef RANGE_GetSequenceDuration
inline Sequence* LookupSequence(AnimationManager* manager, unsigned id) {
    SequenceRef ref;
    InitSequence(&ref, 0);
    if (FindSequence(manager->sequences, id, &ref)) {
        Sequence* sequence = GetSequence(&ref);
        ReleaseSequence(&ref, -1);
        return sequence;
    }
    ReleaseSequence(&ref, -1);
    return 0;
}

float GetSequenceDuration(Animation* animation, const Name& name) {
    unsigned id = GetSequenceID(animation->manager, name.text);
    if (id != invalidID) {
        Sequence* sequence = LookupSequence(animation->manager, id);
        if (sequence)
            return sequence->duration;
    }
    return zero;
}
#endif

#ifdef RANGE_MarkAnimationPhysics
void MarkAnimationPhysics(EntityView* entity) {
    Physics* physics = GetPhysics(entity);
    if (physics)
        physics->pending = true;
}
#endif

#ifdef RANGE_Script_AnimGBSequenceGetSequenceDuration
int Script_AnimGBSequenceGetSequenceDuration(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_AnimGBSequenceGetSequenceDuration", expectedArgs,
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
    if (name.text == emptyName) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    Animation* animation = GetAnimation(entity);
    if (animation) {
        PushFloat(&args, GetSequenceDuration(animation, name));
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 1;
    }
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

extern int resetArgs;
extern const float one;
extern const Point origin;
extern const Rotation identity;
void SetIdle(Animation*, bool);
bool HasManager(AnimationManager**);
AnimationManager* GetManager(AnimationManager**);
void ResetManager(AnimationManager*);
unsigned* CurrentID(Animation*);
void ResetSequence(AnimationManager*, unsigned);
void* GetRoot(AnimationManager*);
void SetRootTransform(void*, const Transform*);
Transform* SetAnimationTransform(Transform*, const Point&, const Rotation&, float);
void MarkAnimationPhysics(EntityView*);

#ifdef RANGE_Script_AnimGBReset
int Script_AnimGBReset(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_AnimGBReset", resetArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Animation* animation = GetAnimation(entity);
    if (animation) {
        SetIdle(animation, false);
        if (HasManager(&animation->manager)) {
            ResetManager(GetManager(&animation->manager));
            unsigned id = *CurrentID(animation);
            ResetSequence(GetManager(&animation->manager), id);
            Transform transform;
            SetRootTransform(GetRoot(GetManager(&animation->manager)),
                             SetAnimationTransform(&transform, origin, identity, one));
        }
        MarkAnimationPhysics(entity);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

extern int sequenceArgs;
void PlayAnimationSequence(Animation*, const Name&, bool, float, float, bool);

#ifdef RANGE_Script_AnimGBSequence
inline void ReadSequenceArgs(ScriptArgs& args, Handle& owner, Name& name, bool& loop,
                             float& duration, float& startTime, bool& refreshPhysics) {
    int count = Count(&args);
    if (count > 5) {
        refreshPhysics = false;
        PopBool(&args, refreshPhysics);
    }
    if (count > 4) {
        startTime = zero;
        PopFloat(&args, startTime);
    }
    if (count > 3) {
        duration = zero;
        PopFloat(&args, duration);
    }
    if (count > 2) {
        loop = false;
        PopBool(&args, loop);
    }
    if (count > 1)
        PopName(&args, name);
    if (count > 0)
        PopHandle(&args, owner);
}

int Script_AnimGBSequence(ScriptState* state) {
    ScriptArgs args = {state};
    unsigned supplied = Count(&args);
    if (supplied < 2) {
        Message message;
        InitMessage(&message, message.text, sizeof(message.text),
                    "Too few arguments passed to %s - got %d, needed %d");
        Message& named = AddName(message, "Script_AnimGBSequence");
        Message& actual = AddUnsigned(named, supplied);
        Message& complete = AddNumber(actual, sequenceArgs);
        ScriptError(&args, GetMessage(&complete));
        ReleaseMessage(&message, 0);
    }
    Handle owner;
    Name name = {emptyName};
    bool loop = false;
    float duration = zero;
    float startTime = zero;
    bool refreshPhysics = false;
    ReadSequenceArgs(args, owner, name, loop, duration, startTime, refreshPhysics);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    if (name.text == emptyName) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    Animation* animation = GetAnimation(entity);
    if (animation) {
        float offset = zero;
        if (startTime > zero) {
            if (duration > zero) {
                offset = startTime / duration;
            } else {
                float length = GetSequenceDuration(animation, name);
                if (length > zero)
                    offset = startTime / length;
            }
        }
        PlayAnimationSequence(animation, name, loop, duration, offset, true);
        if (refreshPhysics)
            MarkAnimationPhysics(entity);
    }
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
