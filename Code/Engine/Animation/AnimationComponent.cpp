#include "Animation/AnimationEventList.h"
#include "Components/DescriptorAccessors.h"
#include "NiSystem/NiMemObject.h"

struct BoolSetting {
    unsigned metadata;
    bool value;
};
struct Storage {
    char unknown[0x154];
    BoolSetting clearTranslation;
    BoolSetting clearRotation;
};

struct TaskManager;
struct AnimationComponent;
struct VisibleNode {
    AnimationComponent* component;
};
struct VisibleIterator {
    VisibleNode** list;
    VisibleNode* current;
};

union TypeID { unsigned value; unsigned char prefix[4]; };

// Shutdown is compiled separately and sees the pooled globals through one base.
#ifdef RANGE_AnimationShutdown
struct AnimationState {
    char unknown[0x2e0];
    Accessors* descriptors[12];
    char reserved[12];
    Name missingTranslation;
    char gap1[12];
    Name missingRotation;
    char gap2[12];
    Name missingScale;
    char gap3[12];
    Name loadFailed;
    char gap4[12];
    Name componentName;
    char gap5[12];
    Name category;
    TypeID id;
    unsigned reservedID;
    unsigned registration[2];
    unsigned char type;
    char padding[15];
    Name events[543];
};
#endif

extern "C" {
#ifdef RANGE_AnimationShutdown
extern AnimationState animation;
#endif
#ifdef RANGE_AnimationStartup
// Earlier members of the same pooled BSS block. Their types remain unresolved.
#pragma force_active on
#include "animation_bss.h"

Accessors* descriptors[12];
static unsigned reserved[3];
Name missingTranslation;
static unsigned translationData[3];
Name missingRotation;
static unsigned rotationData[3];
Name missingScale;
static unsigned scaleData[3];
Name loadFailed;
static unsigned failureData[3];
Name componentName;
static unsigned componentData[3];
Name category;
TypeID animationID;
static unsigned reservedID;
unsigned registration[2];
unsigned char animationType;
static unsigned typeData[3];
Name events[543];
Accessors* behaviorFile;
Accessors* animationList;
Accessors* sphereRadius;
Accessors* rootTranslation;
Accessors* rootRotation;
Accessors* characterName;
Accessors* variables;
Accessors* variableTypes;
Accessors* boolVariables;
Accessors* integerVariables;
Accessors* floatVariables;
Accessors* ignoreAudio;
#pragma force_active reset
#endif
extern TaskManager* taskManager;
TaskManager* GetTaskManager();
unsigned* InitTag(unsigned*, unsigned);
Name* ConstructName(Name*, const char*);
void* DestroyName(void*, int);
void SetNames(Accessors*, const Name&, const Name&, const Name&, const Name&, bool);
void SetAccessors(Accessors*, Writer, Reader);

#ifdef RANGE_ConstructName
Name* ConstructName(Name* name, const char* value) {
    name->text = Intern(value);
    return name;
}
#endif

#ifdef RANGE_AllocationTag
unsigned* InitTag(unsigned* tag, unsigned value) {
    *tag = value;
    return tag;
}
#endif

#ifdef RANGE_DescriptorNames
void SetNames(Accessors* descriptor, const Name& name, const Name& group,
              const Name& type, const Name& description, bool externalAsset) {
    CopyInternedName(&descriptor->fields[0], name);
    CopyInternedName(&descriptor->fields[1], group);
    CopyInternedName(&descriptor->fields[2], type);
    CopyInternedName(&descriptor->fields[3], description);
    descriptor->externalAsset = externalAsset;
}
#endif

void SetClearTranslation(Storage*, const void*);
void SetClearRotation(Storage*, const void*);
const void* GetClearTranslation(Storage*);
const void* GetClearRotation(Storage*);
#ifdef RANGE_RootSettings
void WriteBool(BoolSetting*, const void*);
const void* ReadBool(BoolSetting*);
void SetClearTranslation(Storage* self, const void* value) { WriteBool(&self->clearTranslation, value); }
const void* GetClearTranslation(Storage* self) { return ReadBool(&self->clearTranslation); }
void SetClearRotation(Storage* self, const void* value) { WriteBool(&self->clearRotation, value); }
const void* GetClearRotation(Storage* self) { return ReadBool(&self->clearRotation); }
#endif

// Root overrides receive the storage object before the descriptor.
const void* ReadRotation(Storage*, Accessors*);
void WriteRotation(Storage*, Accessors*, const void*);
const void* ReadTranslation(Storage*, Accessors*);
void WriteTranslation(Storage*, Accessors*, const void*);
#ifdef RANGE_RootRotation
const void* ReadRotation(Storage* self, Accessors*) { return GetClearRotation(self); }
void WriteRotation(Storage* self, Accessors*, const void* value) { SetClearRotation(self, value); }
#endif
#ifdef RANGE_RootTranslation
void SetAccessors(Accessors* descriptor, Writer write, Reader read) {
    descriptor->write = write;
    descriptor->read = read;
}
const void* ReadTranslation(Storage* self, Accessors*) { return GetClearTranslation(self); }
void WriteTranslation(Storage* self, Accessors*, const void* value) { SetClearTranslation(self, value); }
#endif

#ifdef RANGE_AnimationTaskManager
TaskManager* GetTaskManager() { return taskManager; }
#endif

void UpdateAnimation(int);
void BuildVisibleSet(int);
void GeneratePose(int);
void UpdateTransforms(int);

#ifdef RANGE_AnimationTasks
extern unsigned char animationType;
void UpdateGroup(unsigned char, int);
void CollectVisible(unsigned char);
VisibleNode** VisibleList(unsigned char, int);
void NextVisible(VisibleIterator*);
void Pose(AnimationComponent*);
void Transform(AnimationComponent*);

void UpdateAnimation(int group) { UpdateGroup(animationType, group); }
void BuildVisibleSet(int) { CollectVisible(animationType); }

void GeneratePose(int group) {
    VisibleIterator it;
    it.list = VisibleList(animationType, group);
    it.current = 0;
    if (it.list) it.current = *it.list;
    while (it.current) {
        Pose(it.current->component);
        NextVisible(&it);
    }
}

void UpdateTransforms(int group) {
    VisibleIterator it;
    it.list = VisibleList(animationType, group);
    it.current = 0;
    if (it.list) it.current = *it.list;
    while (it.current) {
        Transform(it.current->component);
        NextVisible(&it);
    }
}
#endif

// The registration call supplies all sixteen bytes. The Wii helper keeps only
// the first four and the copy operation transfers that word unchanged.
TypeID* CopyTypeID(TypeID*, const TypeID*);
TypeID* MakeTypeID(TypeID*, unsigned char, unsigned char, unsigned char, unsigned char, unsigned, unsigned, unsigned, unsigned,
                   unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
#ifdef RANGE_AnimationTypeID
TypeID* CopyTypeID(TypeID* out, const TypeID* id) {
    out->value = id->value;
    return out;
}
TypeID* MakeTypeID(TypeID* id, unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned, unsigned, unsigned, unsigned,
                   unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned) {
    id->prefix[0] = a;
    id->prefix[1] = b;
    id->prefix[2] = c;
    id->prefix[3] = d;
    return id;
}
#endif

#ifdef RANGE_AnimationShutdown
inline void ClearName(Name& name) {
    if (name.text) {
        Name previous = name;
        name.text = Intern(0);
        ReleaseName(&previous);
    }
}
struct PropertyBase {
    virtual ~PropertyBase();
};
void ShutdownAnimation() {
    AnimationState& state = animation;
    int count = 0;
    Name* event = state.events;
    for (; count < 543; ++count, ++event) ClearName(*event);
    ClearName(state.missingTranslation);
    ClearName(state.missingRotation);
    ClearName(state.missingScale);
    ClearName(state.loadFailed);
    Accessors** entry;
    Accessors* property;
    int i;
    entry = state.descriptors;
    for (i = 0; i < 12; ++i, ++entry) {
        property = *entry;
        AssignName(&property->fields[0], 0);
        AssignName(&property->fields[1], 0);
        AssignName(&property->fields[2], 0);
        AssignName(&property->fields[3], 0);
        delete reinterpret_cast<PropertyBase*>(property);
    }
    ClearName(state.componentName);
    ClearName(state.category);
}
#endif

#ifdef RANGE_AnimationStartup
extern const Name floatName, boolName, intName, stringName;
unsigned char RegisterType(void*);
void RegisterTask(TaskManager*, void (*)(int), int, const Name&);
Accessors* NewBehavior(void*);
Accessors* NewAnimationList(void*);
Accessors* NewRadius(void*);
Accessors* NewTranslation(void*);
Accessors* NewRotation(void*);
Accessors* NewCharacter(void*);
Accessors* NewVariables(void*);
Accessors* NewTypes(void*);
Accessors* NewBools(void*);
Accessors* NewIntegers(void*);
Accessors* NewFloats(void*);
Accessors* NewAudio(void*);

#define ALLOCATE_PROPERTY(slot, size, ctor) \
    unsigned flags, tag; flags = *InitTag(&tag, 0); \
    Accessors* memory = (Accessors*)NiNewObject(sizeof(size), &flags); \
    if (memory) memory = ctor(memory); \
    slot = memory

#define PROPERTY(index, slot, size, ctor, label, type) { \
    ALLOCATE_PROPERTY(slot, size, ctor); \
    Name name, group, description; \
    ConstructName(&name, label); \
    ConstructName(&group, 0); \
    ConstructName(&description, 0); \
    SetNames(slot, name, group, type, description, false); \
    DestroyName(&description, -1); \
    DestroyName(&group, -1); \
    DestroyName(&name, -1); \
    descriptors[index] = slot; \
}

#define NAMED_PROPERTY(index, slot, size, ctor, label, typeName, external) { \
    ALLOCATE_PROPERTY(slot, size, ctor); \
    Name name, group, type, description; \
    ConstructName(&name, label); \
    ConstructName(&group, 0); \
    ConstructName(&type, typeName); \
    ConstructName(&description, 0); \
    SetNames(slot, name, group, type, description, external); \
    DestroyName(&description, -1); \
    DestroyName(&type, -1); \
    DestroyName(&group, -1); \
    DestroyName(&name, -1); \
    descriptors[index] = slot; \
}

#define TASK(callback, group, label) { \
    Name name; \
    ConstructName(&name, label); \
    RegisterTask(GetTaskManager(), callback, group, name); \
    DestroyName(&name, -1); \
}

void StartAnimation() {
    animationType = RegisterType(registration);
#define ANIMATION_EVENT(id, text) AssignName(&events[id], text);
    FOR_EACH_ANIMATION_EVENT(ANIMATION_EVENT)
#undef ANIMATION_EVENT
    AssignName(&missingTranslation, "Translation property not found.");
    AssignName(&missingRotation, "Rotation property not found.");
    AssignName(&missingScale, "Scale property not found.");
    AssignName(&loadFailed, "NIF file load failed.");
    AssignName(&componentName, "AnimationComponent");
    AssignName(&category, "Animation");

    TypeID id;
    CopyTypeID(&animationID, MakeTypeID(&id, 0x87, 0xb8, 0x54, 0x59, 0x18, 0xea, 0x45, 0x5d,
                                        0xa6, 0x20, 0x82, 0xc7, 0x74, 0x99, 0x86, 0xf1));

    NAMED_PROPERTY(0, behaviorFile, Accessors, NewBehavior, "Behavior File Path", "Havok Filename", true);
    NAMED_PROPERTY(1, animationList, CollectionAccessors, NewAnimationList, "Animation List Path", "Animation List Filename", true);
    PROPERTY(2, sphereRadius, Accessors, NewRadius, "Override Bounding Sphere Radius", floatName);
    PROPERTY(3, rootTranslation, Accessors, NewTranslation, "ClearRootTranslation", boolName);
    SetAccessors(rootTranslation, (Writer)WriteTranslation, (Reader)ReadTranslation);
    PROPERTY(4, rootRotation, Accessors, NewRotation, "ClearRootRotation", boolName);
    SetAccessors(rootRotation, (Writer)WriteRotation, (Reader)ReadRotation);
    PROPERTY(5, characterName, Accessors, NewCharacter, "CharacterName", stringName);
    NAMED_PROPERTY(6, variables, CollectionAccessors, NewVariables, "AnimationVariableList", "AnimationVariable", false);
    NAMED_PROPERTY(7, variableTypes, CollectionAccessors, NewTypes, "AnimationVariableTypeList", "AnimationVariableType", false);
    PROPERTY(8, boolVariables, CollectionAccessors, NewBools, "AnimationVariableBoolList", boolName);
    PROPERTY(9, integerVariables, CollectionAccessors, NewIntegers, "AnimationVariableIntegerList", intName);
    PROPERTY(10, floatVariables, CollectionAccessors, NewFloats, "AnimationVariableFloatList", floatName);
    PROPERTY(11, ignoreAudio, Accessors, NewAudio, "IgnoreAudioEvents", boolName);

    for (int group = 0; group <= 5; ++group) {
        TASK(UpdateAnimation, group, "AnimationComponent::TaskManager_UpdateCallback");
    }
    TASK(BuildVisibleSet, 6, "AnimationComponent::TaskManager_BuildVisibleSet");
    for (int group = 0; group <= 5; ++group) {
        TASK(GeneratePose, group, "AnimationComponent::TaskManager_GeneratePose");
        TASK(UpdateTransforms, group, "AnimationComponent::TaskManager_UpdateTransforms");
    }
}
#endif
}
