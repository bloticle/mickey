#include "Components/ComponentHeader.h"
#include "Components/PropertyStorage.h"
#include "NiSystem/NiMemObject.h"

typedef ValueStorage<PropertyByte> Flag;
typedef ValueStorage<int> Integer;
typedef ValueStorage<float> Number;
typedef ValueStorage<PropertyTriple> Vector;
typedef ValueStorage<Name> Text;
typedef ValueStorage<JPSGeneralEntity*> Entity;
typedef PropertyArray<void*> List;
struct Transform { PropertyMatrix rotation; PropertyTriple translation; float scale; };
struct Listener : ComponentHeader { const char* listener; };
struct SceneNode : Listener { char unknown30[0x3A]; bool pending; };
struct Table { unsigned storage[8]; };
struct Link { void* target; };

extern "C" {
extern Name componentType;
extern char baseType[];
extern const char componentDispatch[];
extern const float zero, one, negativeOne;
void InitReference(Link*, void*);
void InitRoot(Link*, void*);
void InitNode(Link*, void*);
void InitEntity(Link*);
void InitEvents(const char**);
void InitVector(PropertyTriple*, float, float, float);
void InitPair(PropertyPair*, float, float);
void InitPoint(PropertyTriple*);
void InitTransform(Transform*);
void Identity(Transform*);
void InitRotation(PropertyQuad*);
void InitMatrixRow(PropertyQuad*);
void InitArray(List*, int);

inline void Install(ComponentHeader* self) {
    self->dispatch = componentDispatch;
    self->secondary.dispatch = componentDispatch + 0x10;
}
inline void InstallListener(Listener* self) {
    Install(self);
    self->listener = componentDispatch + 0x318;
}

struct BrainSettings {
    unsigned state;
    bool enabled, active;
    unsigned data[4];
    bool paused;
    unsigned flags;
    bool pending;
    PropertyTriple position;
    bool ready;
};
struct BrainValues {
    const char* dispatch;
    PropertyTriple position;
    unsigned values[16];
};
struct BrainIndices {
    const char* dispatch;
    int indices[4];
    unsigned flags;
    int current;
    unsigned state;
};
extern const char indexDispatch[];
BrainValues* InitBrainValues(BrainValues*);
BrainIndices* InitBrainIndices(BrainIndices*);
BrainSettings* InitBrainSettings(BrainSettings*);

#ifdef RANGE_InitBrainSettings
BrainSettings* InitBrainSettings(BrainSettings* self) {
    self->state = 0;
    self->enabled = false;
    self->active = false;
    self->data[0] = 0;
    self->data[1] = 0;
    self->data[2] = 0;
    self->data[3] = 0;
    self->paused = false;
    self->flags = 0;
    self->pending = false;
    self->position.x = zero;
    self->position.y = zero;
    self->position.z = zero;
    self->ready = false;
    return self;
}
#elif defined(RANGE_InitBrainIndices)
BrainIndices* InitBrainIndices(BrainIndices* self) {
    self->dispatch = indexDispatch;
    self->indices[0] = -1;
    self->indices[1] = -1;
    self->indices[2] = -1;
    self->indices[3] = -1;
    self->flags = 0;
    self->current = -1;
    self->state = 0;
    return self;
}
#elif defined(RANGE_InitPair)
void InitPair(PropertyPair* pair, float x, float y) {
    pair->x = x;
    pair->y = y;
}
#else

#if defined(RANGE_SceneGraph)
struct Component : Listener {
    bool active;
    Text filePath;
    Entity rootPointer;
    Flag forceUpdate, useDelta;
    bool loaded, updated, enabled, paused;
    Link scene, root;
    float time;
    Link node;
    bool pending, visible;
};
void InitPath(Text*);
void InitGraphRoot(Entity*);
void InitForceUpdate(Flag*);
void InitUseDelta(Flag*);
void InitScene(Link*, void*);
inline void Initialize(Component* self) {
    InitListener(&self->listener);
    InstallListener(self);
    self->active = false;
    InitPath(&self->filePath);
    InitGraphRoot(&self->rootPointer);
    InitForceUpdate(&self->forceUpdate);
    InitUseDelta(&self->useDelta);
    self->loaded = false;
    self->updated = false;
    self->enabled = true;
    self->paused = false;
    InitScene(&self->scene, 0);
    InitRoot(&self->root, 0);
    self->time = zero;
    InitNode(&self->node, 0);
    self->pending = false;
    self->visible = true;
}

#elif defined(RANGE_PlaneProxy)
struct Component : SceneNode {
    unsigned plane;
    bool active;
};
inline void Initialize(Component* self) {
    InstallListener(self);
    self->plane = 0;
    self->active = false;
}

#elif defined(RANGE_VolumeProxy)
struct Component : SceneNode {
    char unknown6C[12];
    PropertyTriple extent;
    unsigned volume, unknown88;
};
inline void Initialize(Component* self) {
    InstallListener(self);
    self->extent.x = zero;
    self->extent.y = zero;
    self->extent.z = zero;
    self->volume = 0;
}

#elif defined(RANGE_Particles)
struct Component : ComponentHeader {
    bool active;
    List particles;
    unsigned state, count;
    bool started, stopped;
    Link particle, root;
    unsigned unknown4C;
    float scale, elapsed;
    bool pending;
    int index;
};
void InitParticleArray(List*, int);
void InitParticle(Link*, void*);
inline void Initialize(Component* self) {
    Install(self);
    self->active = false;
    InitParticleArray(&self->particles, 14);
    self->state = 0;
    self->count = 0;
    self->started = false;
    self->stopped = false;
    InitParticle(&self->particle, 0);
    InitRoot(&self->root, 0);
    self->scale = one;
    self->elapsed = zero;
    self->pending = false;
    self->index = -1;
}

#elif defined(RANGE_EntityTracker)
struct Component : ComponentHeader {
    unsigned unknown2C;
    Integer bufferSize;
    unsigned count;
    List samples;
    PropertyTriple position;
    bool valid;
    PropertyTriple velocity;
    bool enabled, reset;
    Link links[4];
    bool tracking;
    float elapsed, interval;
    Link source, target;
    bool started, updated;
    float time;
    bool active;
};
void InitBufferSize(Integer*);
void InitSamples(List*, int);
inline void Initialize(Component* self) {
    Install(self);
    InitBufferSize(&self->bufferSize);
    self->count = 0;
    InitSamples(&self->samples, 0);
    self->position.x = zero;
    self->position.y = zero;
    self->position.z = zero;
    self->valid = false;
    InitVector(&self->velocity, zero, zero, zero);
    self->enabled = false;
    self->reset = false;
    InitReference(&self->links[0], 0);
    InitReference(&self->links[1], 0);
    InitReference(&self->links[2], 0);
    InitReference(&self->links[3], 0);
    self->tracking = false;
    self->elapsed = zero;
    self->interval = zero;
    InitReference(&self->source, 0);
    InitReference(&self->target, 0);
    self->started = false;
    self->updated = false;
    self->time = zero;
    self->active = false;
}

#elif defined(RANGE_Parent)
struct Component : ComponentHeader {
    bool active;
    Entity parent;
    Text bone;
    Integer rotateMode;
    Vector offset;
    unsigned state, count;
    bool attached, unknown61, pending;
    unsigned flags;
    bool dirty, ready;
    Transform local, world, relative;
    unsigned index, handle;
    Link node, target, root;
    int boneIndex;
    Transform basis;
};
void InitParentEntity(Entity*);
void InitAttachName(Text*);
void InitRotateMode(Integer*);
void InitOffset(Vector*);
inline void Initialize(Component* self) {
    Install(self);
    self->active = false;
    InitParentEntity(&self->parent);
    InitAttachName(&self->bone);
    InitRotateMode(&self->rotateMode);
    InitOffset(&self->offset);
    self->state = 0;
    self->count = 0;
    self->attached = false;
    self->pending = false;
    self->flags = 0;
    self->dirty = false;
    self->ready = false;
    InitTransform(&self->local);
    InitTransform(&self->world);
    InitTransform(&self->relative);
    self->index = 0;
    InitHandle(&self->handle);
    InitNode(&self->node, 0);
    InitEntity(&self->target);
    InitNode(&self->root, 0);
    self->boneIndex = -1;
    InitTransform(&self->basis);
    Identity(&self->basis);
}

#elif defined(RANGE_AIController)
struct Component : ComponentHeader {
    unsigned state;
    PropertyTriple direction;
    float speed;
    unsigned target;
    float elapsed;
};
inline void Initialize(Component* self) {
    Install(self);
    self->state = 0;
    InitVector(&self->direction, zero, zero, zero);
    self->speed = zero;
    self->target = 0;
    self->elapsed = zero;
}

#elif defined(RANGE_TriggerVolume)
struct Component : Listener {
    bool enabled;
    Link target;
    unsigned state, count;
    List objects;
    unsigned index;
    float elapsed;
    bool enter, exit;
    List contacts;
    unsigned flags[3];
    Number delay;
    Integer times;
};
void InitVolumeTarget(Link*, void*);
void InitPlaneObjects(List*, int);
void InitVolumeList(List*, int);
void InitVolumeFlags(unsigned*);
void InitDelay(Number*);
void InitTimes(Integer*);
inline void Initialize(Component* self) {
    InitListener(&self->listener);
    InstallListener(self);
    self->enabled = false;
    InitVolumeTarget(&self->target, 0);
    self->state = 0;
    self->count = 0;
    InitPlaneObjects(&self->objects, 14);
    self->index = 0;
    self->elapsed = zero;
    self->enter = true;
    self->exit = true;
    InitVolumeList(&self->contacts, 0);
    InitVolumeFlags(self->flags);
    InitDelay(&self->delay);
    InitTimes(&self->times);
}

#elif defined(RANGE_SplineKnot)
struct Component : Listener {
    unsigned unknown30;
    Vector incoming, outgoing;
    Entity nextStop, branch;
    Number mainTime, branchTime;
    bool ready;
    PropertyTriple point, tangent, normal;
    Link previous, next;
    List paths[2], knots[2];
    float mainLength, branchLength;
    unsigned index;
    bool active;
};
void InitIncoming(Vector*);
void InitOutgoing(Vector*);
void InitNextStop(Entity*);
void InitBranchPath(Entity*);
void InitMainTime(Number*);
void InitBranchTime(Number*);
void InitSplineLink(Link*, int);
void InitPaths(List*, int);
inline void Initialize(Component* self) {
    InitListener(&self->listener);
    InstallListener(self);
    InitIncoming(&self->incoming);
    InitOutgoing(&self->outgoing);
    InitNextStop(&self->nextStop);
    InitBranchPath(&self->branch);
    InitMainTime(&self->mainTime);
    InitBranchTime(&self->branchTime);
    self->ready = false;
    InitPoint(&self->point);
    InitPoint(&self->tangent);
    InitPoint(&self->normal);
    InitSplineLink(&self->previous, 0);
    InitSplineLink(&self->next, 0);
    InitPaths(&self->paths[0], 0);
    InitPaths(&self->paths[1], 0);
    InitArray(&self->knots[0], 0);
    InitArray(&self->knots[1], 0);
    self->mainLength = negativeOne;
    self->branchLength = negativeOne;
    self->index = 0;
    self->active = false;
}

#elif defined(RANGE_PlayerController)
struct Component : ComponentHeader {
    const char *events, *listener;
    bool active;
    unsigned state;
    Link player;
    unsigned handle;
    float time, elapsed;
    char controller[0x2C], stick[8];
    PropertyPair input;
    bool enabled, pressed;
    char unknown8A[6];
    PropertyQuad direction;
    bool moving, turning, jumping;
    PropertyPair filtered;
    float speed;
    PropertyTriple velocity;
    unsigned actions, buttons, unknownC4;
};
void InitPlayerLink(Link*, void*);
void InitPlayerState(void*);
void InitStick(void*);
inline void Initialize(Component* self) {
    InitEvents(&self->events);
    InitListener(&self->listener);
    Install(self);
    self->events = componentDispatch + 0x318;
    self->listener = componentDispatch + 0x32C;
    self->active = false;
    self->state = 0;
    InitPlayerLink(&self->player, 0);
    InitHandle(&self->handle);
    self->time = zero;
    self->elapsed = zero;
    InitPlayerState(self->controller);
    InitStick(self->stick);
    InitPair(&self->input, zero, zero);
    self->enabled = false;
    self->pressed = false;
    InitMatrixRow(&self->direction);
    self->moving = false;
    self->turning = false;
    self->jumping = false;
    InitPair(&self->filtered, zero, zero);
    self->speed = zero;
    InitVector(&self->velocity, zero, zero, zero);
    self->actions = 0;
    self->buttons = 0;
}

#elif defined(RANGE_AnimationGB)
struct Component : SceneNode {
    const char* animationListener;
    bool initialized;
    Link animator;
    bool playing, paused, pending;
    Integer sequence;
    Flag startActive;
    Name clip;
    unsigned handle;
    bool looping;
    float rate, time;
    bool complete;
};
void InitAnimationListener(const char**);
void InitAnimator(Link*, void*);
void InitSequence(Integer*);
void InitStartActive(Flag*);
void InitName(Name*, const char*);
inline void Initialize(Component* self) {
    InitAnimationListener(&self->animationListener);
    InstallListener(self);
    self->animationListener = componentDispatch + 0x34C;
    self->initialized = false;
    InitAnimator(&self->animator, 0);
    self->playing = false;
    self->paused = false;
    self->pending = false;
    InitSequence(&self->sequence);
    InitStartActive(&self->startActive);
    InitName(&self->clip, 0);
    InitHandle(&self->handle);
    self->looping = false;
    self->rate = one;
    self->time = zero;
    self->complete = false;
}

#elif defined(RANGE_Animation)
struct Component : SceneNode {
    unsigned state;
    unsigned channels[9];
    unsigned unknown94, count;
    bool playing;
    Link current, previous, next;
    unsigned active, queued;
    Table clips;
    unsigned flags[4];
    char unknownE4[0x38];
    unsigned index, remaining;
    bool enabled;
    int mode;
    bool update, paused;
    PropertyQuad rotation;
    List sequences, queue;
    bool pendingStart;
    Number first, second;
    char unknown164[12];
};
void InitAnimationState(unsigned*);
void InitSplineLink(Link*, int);
void InitAnimLink(Link*, int);
unsigned AnimHash(const void*);
bool AnimEqual(const void*, const void*);
void InitAnimTable(Table*, int, int, unsigned (*)(const void*), bool (*)(const void*, const void*));
void InitAnimList(List*, int);
void InitAnimQueue(List*, int);
void InitAnimFirst(Number*);
void InitAnimSecond(Number*);
inline void Initialize(Component* self) {
    InstallListener(self);
    self->pending = false;
    InitAnimationState(&self->state);
    self->channels[0] = 0;
    self->channels[1] = 0;
    self->channels[2] = 0;
    self->channels[3] = 0;
    self->channels[4] = 0;
    self->channels[5] = 0;
    self->channels[6] = 0;
    self->channels[7] = 0;
    self->channels[8] = 0;
    self->count = 0;
    self->playing = false;
    InitSplineLink(&self->current, 0);
    InitAnimLink(&self->previous, 0);
    InitAnimLink(&self->next, 0);
    self->active = 0;
    self->queued = 0;
    InitAnimTable(&self->clips, 0, 2, AnimHash, AnimEqual);
    self->flags[0] = 0;
    self->flags[1] = 0;
    self->flags[2] = 0;
    self->flags[3] = 0;
    self->index = 0;
    self->remaining = 0;
    self->enabled = true;
    self->mode = 2;
    self->update = true;
    self->paused = false;
    InitRotation(&self->rotation);
    InitAnimList(&self->sequences, 0);
    InitAnimQueue(&self->queue, 0);
    self->pendingStart = false;
    InitAnimFirst(&self->first);
    InitAnimSecond(&self->second);
}
#elif defined(RANGE_InputOutput)
struct Component : Listener {
    const char* events;
    bool active;
    Table inputs, outputs;
};
unsigned AnimHash(const void*);
bool AnimEqual(const void*, const void*);
unsigned InputHash(const void*);
bool InputEqual(const void*, const void*);
typedef unsigned (*Hash)(const void*);
typedef bool (*Equal)(const void*, const void*);
void InitInputs(Table*, int, int, Hash, Equal);
void InitOutputs(Table*, int, int, Hash, Equal);
inline void Initialize(Component* self) {
    InitListener(&self->listener);
    InitEvents(&self->events);
    InstallListener(self);
    self->events = componentDispatch + 0x32C;
    self->active = false;
    InitInputs(&self->inputs, 0, 0, InputHash, InputEqual);
    InitOutputs(&self->outputs, 0, 0, AnimHash, AnimEqual);
}

#elif defined(RANGE_Brain)
struct Component {
    const char* dispatch;
    unsigned unknown04[2];
    Listener base;
    bool active;
    Entity alternate;
    bool enabled, paused, ready, running;
    Link focus, target;
    BrainSettings settings;
    char agent[8];
    char targetData[0x14];
    Link reference;
    unsigned handle, unknownAC;
    bool pending;
    unsigned unknownB4;
    PropertyQuad direction;
    unsigned unknownC8[2];
    PropertyQuad velocity;
    unsigned state;
    BrainValues values;
    BrainIndices indices;
    unsigned unknown154;
    PropertyQuad position;
};
void InitPhysicsInterface(Component*);
void InitAlternate(Entity*);
void InitAgent(void*);
void InitBrainTarget(void*);
void InitBrainReference(Link*, int);
inline void Initialize(Component* self) {
    InitPhysicsInterface(self);
    InitBase(&self->base, &componentType, baseType, BASE_ARGUMENT);
    InitListener(&self->base.listener);
    self->dispatch = componentDispatch;
    self->base.dispatch = componentDispatch + 0x0C;
    self->base.secondary.dispatch = componentDispatch + 0x1C;
    self->base.listener = componentDispatch + 0x324;
    self->active = false;
    InitAlternate(&self->alternate);
    self->enabled = false;
    self->paused = false;
    self->ready = false;
    self->running = false;
    InitReference(&self->focus, 0);
    InitEntity(&self->target);
    InitBrainSettings(&self->settings);
    InitAgent(self->agent);
    InitBrainTarget(self->targetData);
    InitBrainReference(&self->reference, 0);
    InitHandle(&self->handle);
    self->pending = false;
    InitMatrixRow(&self->direction);
    InitMatrixRow(&self->velocity);
    self->state = 0;
    InitBrainValues(&self->values);
    InitBrainIndices(&self->indices);
    InitMatrixRow(&self->position);
}
#endif

void* CreateComponent() {
    unsigned tag = 0;
    Component* self = static_cast<Component*>(NiNewObject(sizeof(Component), &tag));
    if (self) {
#ifndef RANGE_Brain
        InitBase(self, &componentType, baseType, BASE_ARGUMENT);
#endif
        Initialize(self);
    }
    void* result = self;
#ifdef RANGE_Brain
    if (result) result = &self->base.secondary;
#else
    if (result) result = &self->secondary;
#endif
    return result;
}
#endif
}
