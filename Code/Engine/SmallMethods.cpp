// Short methods and callbacks that retail compiled twice or more for related classes.
// One body per define. Owners are not identified, so names describe behaviour only.
#include "Containers/SharedLink.h"

extern "C" {
#define UNKNOWN_METHOD(n) virtual void Unknown##n();
#define UNKNOWN_METHODS4(n) UNKNOWN_METHOD(n##0) UNKNOWN_METHOD(n##1) UNKNOWN_METHOD(n##2) UNKNOWN_METHOD(n##3)

#ifdef SetLinkedObject
struct LinkOwner {
    char unknown00[0x20];
    SharedLink link;
};
void SetLinkedObject(LinkOwner* self, SharedObject* target)
{
    if (target != 0 && self->link.target != target) {
        if (self->link.target != 0)
            self->link.target->Release();
        self->link.target = target;
        if (self->link.target != 0)
            self->link.target->AddReference();
    }
}
#endif

#ifdef AssignPointer
void AddReference(void* target);
void RemoveReference(void* target);

void AssignPointer(void** self, void* target)
{
    if (target != 0)
        AddReference(target);
    if (*self != 0)
        RemoveReference(*self);
    *self = target;
}
#endif

#if defined(SetNamedValue) || defined(CopyWithName)
struct FixedName {
    const char* text;
};
void RetainName(FixedName* name);
void ReleaseName(FixedName* name);

inline void AssignName(FixedName* self, const FixedName* other)
{
    if (self->text != other->text) {
        FixedName copy;
        copy.text = other->text;
        RetainName(&copy);
        ReleaseName(self);
        self->text = copy.text;
    }
}
#endif

#ifdef SetNamedValue
struct NamedValue {
    int unknown00;
    FixedName name;
    int value;
};
void SetNamedValue(void*, NamedValue* target, const FixedName* name, int value)
{
    AssignName(&target->name, name);
    target->value = value;
}
#endif

#ifdef CopyWithName
struct NamedObject {
    char unknown00[0x38];
    FixedName name;
};
void CopyBase(const NamedObject* self, NamedObject* target, void* context);

void CopyWithName(const NamedObject* self, NamedObject* target, void* context)
{
    CopyBase(self, target, context);
    AssignName(&target->name, &self->name);
}
#endif

#ifdef ForwardByReference
int FindByReference(void* self, const int& key);

int ForwardByReference(void* self, int key)
{
    return FindByReference(self, key);
}
#endif

#ifdef IsPresent
int GetHandle();

bool IsPresent()
{
    return GetHandle() != 0;
}
#endif

#ifdef MarkInitialized
struct Holder {
    int unknown00;
    unsigned char* state;
};
void ResetState(unsigned char* state);

void MarkInitialized(Holder* self)
{
    unsigned char* state = self->state;
    ResetState(state);
    *state = 1;
}
#endif

#ifdef SetKindAndRetain
void AddReference(void* object);

char* SetKindAndRetain(char* self)
{
    self[0x14] = 3;
    AddReference(self);
    return self;
}
#endif

#ifdef MapSmallIndex
int MapSmallIndex(void*, int index)
{
    switch (index) {
    case 0: return FIRST_VALUE;
    case 1: return SECOND_VALUE;
    case 2: return THIRD_VALUE;
    default: return 0;
    }
}
#endif

#ifdef ValidateLoaded
struct Loadable {
    char unknown00[0x1c];
    void* data;
};
extern const char ErrorText[];
void ReportError(void* log, const char* text);

bool ValidateLoaded(const Loadable* self, void* log)
{
    if (self->data == 0) {
        ReportError(log, ErrorText);
        return false;
    }
    return true;
}
#endif

#ifdef LockedQuery
struct LockedObject {
    char unknown00[0x48];
    char lock[0x1c];
    void* target;
};
void EnterLock(void* lock);
void LeaveLock(void* lock);
int Query(void* target);

int LockedQuery(LockedObject* self)
{
    char* lock = self->lock;
    EnterLock(lock);
    int result = Query(self->target);
    LeaveLock(lock);
    return result;
}
#endif

#ifdef CreateFromStream
struct HeapOwner {
    char unknown00[0x288];
    void* heap;
};
struct StreamOwner {
    char unknown00[0x78];
    HeapOwner* owner;
};
void* AllocateFromHeap(void* heap, unsigned size, int flags);
void* ConstructFrom(void* storage, StreamOwner* source);

void* CreateFromStream(void*, StreamOwner* source)
{
    void* object = AllocateFromHeap(source->owner->heap, OBJECT_SIZE, 0);
    if (object != 0)
        object = ConstructFrom(object, source);
    return object;
}
#endif

#ifdef TwoCalls
void FirstCall(void* object, int enabled, int unused);
void SecondCall(void* self, void* argument);

void TwoCalls(char* self, void* argument)
{
    FirstCall(*(void**)(self + 0x44), 1, 0);
    SecondCall(self, argument);
}
#endif

#ifdef ClearIfMissing
struct Target {
    char unknown00[0x38];
    int value;
};
bool IsAvailable(Target* self);

void ClearIfMissing(Target* self)
{
    if (!IsAvailable(self))
        self->value = 0;
}
#endif

#ifdef HasReservedPrefix
const char* GetName(void* object);

bool HasReservedPrefix(void*, void* object)
{
    if (object != 0 && GetName(object) != 0 && GetName(object)[0] == '_')
        return true;
    return false;
}
#endif

#ifdef CompareKeyBytes
int CompareBytes(const void* left, const void* right, unsigned size);

bool CompareKeyBytes(void*, const void* left, const void* right)
{
    if (left == 0)
        return true;
    if (right == 0)
        return false;
    return CompareBytes(left, right, 12) < 0;
}
#endif

#ifdef FindNamedIndex
const char* GetIndexName(int index);
int CompareNames(const char* left, const char* right, unsigned size);

int FindNamedIndex(const char* name)
{
    for (int i = 0; i < 5; ++i) {
        if (CompareNames(GetIndexName(i), name, 0x100) == 0)
            return i;
    }
    return -1;
}
#endif

#ifdef GetFlaggedColor
struct Color {
    float r, g, b, a;
};
struct FlaggedColors {
    char unknown00[0x20];
    unsigned char flags[4];
    Color color;
};
bool GetFlaggedColor(const FlaggedColors* self, int index, Color* result)
{
    if ((self->flags[index] & 0x40) != 0) {
        *result = self->color;
        return true;
    }
    return false;
}
#endif

#ifdef FetchIfMissing
struct CachedLookup {
    char unknown00[0x34];
    const char* name;
    int unknown38;
    void* result;
};
extern const char* emptyName;
void* GetRegistry();
void FindObject(void* registry, const char* name, void** result, int flags);

void FetchIfMissing(CachedLookup* self)
{
    if (self->result == 0 && self->name != emptyName) {
        void* registry = GetRegistry();
        FindObject(registry, self->name, &self->result, 0);
    }
}
#endif

#ifdef CopyResult
void CopyString(char* target, const void* source, const char* second);

char* CopyResult(char* target, const void* source)
{
    CopyString(target, source, target);
    return target;
}
#endif

#ifdef DispatchBaseSlot
void DispatchBase(void* object, void* base);
void** FindSlot(void* object);

void DispatchBaseSlot(void* object)
{
    char* found = (char*)*FindSlot(object);
    if (found != 0) {
        // A null-checked conversion to the base stored at offset 8.
        if (found != 0)
            found += 8;
        DispatchBase(object, found);
    }
}
#endif

#ifdef RoundToNearest
extern const double Zero;
extern const double Half;

int RoundToNearest(double value)
{
    if (value > Zero)
        return (int)(Half + value);
    return (int)(value - Half);
}
#endif

#ifdef IsActive
struct ActiveQuery {
    int unknown00;
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1)
    virtual bool Query();
};
struct ActiveOwner {
    int unknown00[2];
    ActiveQuery* query;
};
bool IsActive(ActiveOwner* self)
{
    bool result = false;
    if (self->query != 0 && self->query->Query())
        result = true;
    return result;
}
#endif

#ifdef CallNextMethods
struct Visitor {
    UNKNOWN_METHODS4(1) UNKNOWN_METHOD(2) UNKNOWN_METHOD(3)
    virtual void Begin(const char* name);
    virtual void End();
};
extern const char SectionName[];

void CallNextMethods(void*, Visitor* visitor)
{
    visitor->Begin(SectionName);
    visitor->End();
}
#endif
}
