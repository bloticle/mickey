// Short lookups, registrations and copies that retail compiled more than once.
// One body per define. Owners are unknown, so the names describe behaviour and unnamed fields stay generic.
#include "Name.h"

struct AllocationHint { unsigned value; };

extern "C" {
#define SLOT(n) virtual void Slot##n();

#ifdef FIND_IN_PROBED_MAP
struct PairKey {
    unsigned first;
    unsigned second;
};
struct MapEntry {
    PairKey key;
    int value;
};
struct ProbedMap {
    MapEntry* entries;
    int count;
    int mask;
};
inline bool SameKey(const PairKey& left, const PairKey& right)
{
    return left.first == right.first && left.second == right.second;
}

int FindOrDefault(const ProbedMap* map, const PairKey* key, int fallback)
{
    if (map->mask > 0) {
        for (unsigned i = map->mask & ((key->first >> 4) * 0x9E3779B1); map->entries[i].key.first != 0xFFFFFFFF;
             i = (i + 1) & map->mask) {
            if (SameKey(map->entries[i].key, *key))
                return map->entries[i].value;
        }
    }
    return fallback;
}
#endif

#ifdef READ_STATUS
struct Status { int words[9]; };
extern bool statusReady;
extern Status currentStatus;
void UpdateStatus();

bool ReadStatus(Status* status)
{
    if (!statusReady)
        return false;
    UpdateStatus();
    *status = currentStatus;
    return true;
}
#endif

#ifdef INSERT_AND_COUNT
struct Tree {
    char unknown[0x20];
    void* root;
    int count;
};
struct TreePosition { void* node; };
void InsertNode(TreePosition* position, void* root, void* value);

Tree* InsertAndCount(Tree* tree, void* value)
{
    TreePosition position;
    InsertNode(&position, tree->root, value);
    tree->count++;
    return tree;
}
#endif

#ifdef STORE_LOOKUP
extern const char lookupName[];
void* Lookup(const char* name);

void StoreLookup(void** target)
{
    *target = Lookup(lookupName);
}
#endif

#ifdef SET_NAMED_ENTRY
struct NamedEntry {
    Name name;
    int value;
};
struct NamedTable {
    int unknown[2];
    NamedEntry* entries;
};

void SetEntry(NamedTable* table, int index, const Name& name, int value)
{
    CopyInternedName(&table->entries[index].name, name);
    table->entries[index].value = value;
}
#endif

#ifdef PUSH_ARGUMENT_NAME
struct ArgumentBase { int words[4]; };
struct ScriptArgument { int word; };
struct ArgumentObject : ArgumentBase, ScriptArgument {
    char unknown14[0x1C];
    Name name;
};
struct ScriptCall {
    int unknown00;
    void* result;
    ScriptArgument* argument;
};
extern const char usageText[];
bool CheckArguments(ScriptCall* call, int kinds);
void ReportError(ScriptCall* call, const char* text, int first, int second);
void ReadName(const char** result, const Name* name);
void ReturnName(void* result, const char* const* name);
void ReleaseText(const char* text);

void PushName(ScriptCall* call)
{
    if (!CheckArguments(call, 8)) {
        ReportError(call, usageText, 0, 0);
        return;
    }
#ifdef DIRECT_NAME
    ReturnName(call->result, &static_cast<ArgumentObject*>(call->argument)->name.text);
#else
    const char* text;
    ReadName(&text, &static_cast<ArgumentObject*>(call->argument)->name);
    ReturnName(call->result, &text);
    ReleaseText(text);
#endif
}
#endif

#ifdef REGISTER_WITH_VERSION
struct Version { int words[3]; };
extern char registration[];
extern const char registeredName[];
extern char registryHead[];
extern Version registeredVersion;
void Register(void* record, const char* name, void* registry);

void RegisterVersion()
{
    Register(registration, registeredName, registryHead);
    registeredVersion.words[0] = 6;
    registeredVersion.words[1] = 3;
    registeredVersion.words[2] = 2;
}
#endif

#ifdef BOTH_ABOVE_LIMIT
struct PackedFlag { signed char value; };
extern const float limit;
PackedFlag CheckLimit(void* part, float value);

PackedFlag CheckBoth(char* object)
{
    PackedFlag result;
    result.value = CheckLimit(object + 0x20, limit).value && CheckLimit(object + 0x50, limit).value;
    return result;
}
#endif

#ifdef GET_TRANSFORM_PART
struct Vector {
    float x, y, z;
    Vector& operator=(const Vector& other)
    {
        float newX = other.x, newY = other.y, newZ = other.z;
        x = newX;
        y = newY;
        z = newZ;
        return *this;
    }
};
struct Rotation {
    float x, y, z, w;
    Rotation& operator=(const Rotation& other)
    {
        float newX = other.x, newY = other.y, newZ = other.z, newW = other.w;
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
        return *this;
    }
};
struct TransformParts {
    char unknown00[0x20];
    unsigned char flags[4];
    Vector translation;
    Rotation rotation;
    float scale;
};
bool GetPart(const TransformParts* parts, unsigned index, float* out)
{
    if (parts->flags[index] & 0x40) {
        if (index == 2)
            *out = parts->scale;
        else if (index == 0)
            *(Vector*)out = parts->translation;
        else
            *(Rotation*)out = parts->rotation;
        return true;
    }
    return false;
}
#endif

#ifdef ACCEPTS_ARGUMENT
struct Filter {
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4)
    virtual bool IsActive();
};
bool AcceptsBase(Filter* filter, void* argument);

bool Accepts(Filter* filter, void* argument)
{
    return filter->IsActive() && AcceptsBase(filter, argument);
}
#endif

#ifdef ASSIGN_NAMED_PAIR
struct NamedPair {
    Name name;
    int first;
    int second;
};

NamedPair& AssignNamedPair(NamedPair& self, const NamedPair& other)
{
    CopyInternedName(&self.name, other.name);
    self.first = other.first;
    self.second = other.second;
    return self;
}
#endif

#ifdef RESET_MEMBER
struct Owner {
    int unknown;
    bool* member;
};
void ResetContents(bool* member);

void ResetMember(Owner* owner)
{
    bool* member = owner->member;
    ResetContents(member);
    *member = false;
}
#endif

#ifdef RELEASE_CHANNELS
struct ChannelOwner {
    char unknown[0x1C];
    void* main;
    void* channels[16];
};
void ReleaseMain(void* main);
void StopChannel(void* channel);
void ReleaseChannel(void* channel);

void ReleaseChannels(ChannelOwner* owner)
{
    if (owner->main)
        ReleaseMain(owner->main);
    for (unsigned i = 0; i < 16; i++) {
        if (owner->channels[i]) {
            StopChannel(owner->channels[i]);
            ReleaseChannel(owner->channels[i]);
        }
    }
}
#endif

#ifdef NEEDS_ROTATION
struct Rotation {
    float x, y, z, w;
    bool operator!=(const Rotation& other) const
    {
        return x != other.x || y != other.y || z != other.z || w != other.w;
    }
};
struct RotationOwner {
    char unknown[0xC];
    Rotation rotation;
    void* source;
};
extern const Rotation invalidRotation;

bool HasRotation(const RotationOwner* owner)
{
    if (owner->source)
        return false;
    return owner->rotation != invalidRotation;
}
#endif

#ifdef FIRST_PRESENT
struct PointerList {
    int unknown;
    unsigned count;
    void** items;
};

void* FirstPresent(const PointerList* list)
{
    for (unsigned i = 0; i < list->count; i++)
        if (list->items[i])
            return list->items[i];
    return 0;
}
#endif

#ifdef REGISTER_PLAIN
extern char record[];
extern const char recordName[];
extern char recordData[];
void Register(void* record, const char* name, void* data, int size, int, int, int, int, int, int, int, int, int, int);

void RegisterPlain()
{
    Register(record, recordName, recordData, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
#endif

#ifdef SET_THREAD_VALUE
struct ThreadMemory { void* value; };
ThreadMemory* GetThreadMemory();

void SetThreadValue(void* value)
{
    GetThreadMemory()->value = value;
}
#endif

#ifdef ASSIGN_SHARED
struct SharedValue { int references; };
void ReleaseShared(SharedValue* value);

SharedValue** AssignShared(SharedValue** self, SharedValue* const* other)
{
    if (*other)
        ++(*other)->references;
    if (*self)
        ReleaseShared(*self);
    *self = *other;
    return self;
}
#endif
}
