// Helpers that retail compiled more than once. They are grouped here because they repeat, not because they shared a file.
// One body per define. Owners are unknown, so the names describe behaviour and unnamed fields stay generic.
#include "Name.h"

extern "C" {
#define UNKNOWN_METHOD(n) virtual void method##n();

#ifdef CLEAR_GLOBAL_ARRAY
struct WordArray {
    int* items;
    unsigned short count;
    unsigned short capacity;
};

struct Allocator {
    char unused;
};

extern WordArray globalArray;
void DestroyItems(WordArray* array);
void FreeItems(Allocator* allocator, int* items);

void ClearGlobalArray()
{
    if (globalArray.items) {
        DestroyItems(&globalArray);
        Allocator allocator;
        allocator.unused = 0;
        FreeItems(&allocator, globalArray.items);
        globalArray.items = 0;
    }
    globalArray.capacity = 0;
}
#endif

#ifdef MATCHES_CURRENT_NAME
struct NameSource {
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1) UNKNOWN_METHOD(2) UNKNOWN_METHOD(3)
    virtual const char* GetName(const void* key);
    virtual NameSource* GetSource();
};

extern NameSource* globalSource;
int CompareText(const char* left, const char* right);

// The comparison result is a packed word whose top byte is the answer.
bool MatchesName(void*, const void* key, const char* text)
{
    return !key ? false : (signed char)((unsigned int)CompareText(text, globalSource->GetSource()->GetName(key)) >> 24) != 0;
}
#endif

#ifdef CONSTRUCT_OWNED
struct OwnedObject {
    const void* vtable;
    char unknown04[0x36];
    bool flag3A;
    bool flag3B;
    char unknown3C[0xC];
    void* owner;
};

extern const char objectVtable[];
void ConstructBase(OwnedObject* self, void* argument);

OwnedObject* ConstructOwned(OwnedObject* self, void* owner, void* argument)
{
    ConstructBase(self, argument);
    self->vtable = objectVtable;
    self->owner = owner;
    self->flag3A = true;
    self->flag3B = true;
    return self;
}
#endif

#ifdef CONSTRUCT_TABLE
struct Parameter {
    void* value;
};

struct Table {
    void* items;
    unsigned short count;
    unsigned short capacity;
    int argument;
    int unknown0C;
    int unknown10;
    Parameter parameter;
};

void Reserve(Table* self, int capacity);

Table* ConstructTable(Table* self, int argument, int capacity, Parameter parameter)
{
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->argument = argument;
    self->unknown0C = 0;
    self->unknown10 = 0;
    self->parameter = parameter;
    if (capacity > 0)
        Reserve(self, capacity);
    return self;
}
#endif

#ifdef FORWARD_WITH_VIRTUAL
#define UNKNOWN_METHODS_8(n) UNKNOWN_METHOD(n##0) UNKNOWN_METHOD(n##1) UNKNOWN_METHOD(n##2) UNKNOWN_METHOD(n##3) \
    UNKNOWN_METHOD(n##4) UNKNOWN_METHOD(n##5) UNKNOWN_METHOD(n##6) UNKNOWN_METHOD(n##7)

struct ForwardingObject {
    UNKNOWN_METHODS_8(0) UNKNOWN_METHODS_8(1) UNKNOWN_METHODS_8(2) UNKNOWN_METHODS_8(3) UNKNOWN_METHODS_8(4)
    UNKNOWN_METHODS_8(5) UNKNOWN_METHODS_8(6) UNKNOWN_METHODS_8(7) UNKNOWN_METHODS_8(8) UNKNOWN_METHODS_8(9)
    UNKNOWN_METHOD(100)
    virtual void* GetFirstArgument();
};

void Forward(void* self, float value, void* got, void* second, void* third, void* fourth);

void ForwardWithValue(ForwardingObject* self, float value, void*, void* second, void* third, void* fourth)
{
    Forward(self, value, self->GetFirstArgument(), second, third, fourth);
}
#endif

#ifdef CAST_FROM_INTERFACE
struct TypedPart {
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1)
    virtual int GetType();
};

struct FirstPart {
    int words[26];
};

struct TypedObject : FirstPart, TypedPart {
};

// The typed interface sits 0x68 bytes into the object.
static inline bool HasExpectedType(TypedPart* part) { return part->GetType() == 2; }

TypedObject* CastFromInterface(TypedPart* part)
{
    return HasExpectedType(part) ? static_cast<TypedObject*>(part) : 0;
}
#endif

#ifdef CONSTRUCT_WITH_ZERO
void* ConstructWith(void* self, void* first, int second);

void* ConstructDefault(void* self, void* first)
{
    ConstructWith(self, first, 0);
    return self;
}
#endif

#ifdef FORWARD_COPY_AT_14
void CopyBase(char* source, void* target);
void CopyValue(void* target, const void* source);

void CopyMembers(char* source, void* target)
{
    CopyBase(source, target);
    CopyValue(target, source + 0x14);
}
#endif

#ifdef ASSIGN_THREE_NAMES
struct NameTriple {
    Name names[3];
};

NameTriple* AssignNames(NameTriple* self, const NameTriple* other)
{
    CopyInternedName(&self->names[0], other->names[0]);
    CopyInternedName(&self->names[1], other->names[1]);
    CopyInternedName(&self->names[2], other->names[2]);
    return self;
}
#endif

#ifdef MARK_LINKED
struct MarkedObject {
    char unknown[0x32D];
    bool marked;
};

struct LinkedOwner {
    char unknown[0xB0];
    MarkedObject* linked;
};

void UpdateBase(LinkedOwner* self);

void UpdateAndMark(LinkedOwner* self)
{
    UpdateBase(self);
    MarkedObject* linked = self->linked;
    if (linked)
        linked->marked = true;
}
#endif

#ifdef VISIT_WITH_BYTE
struct ByteArgument {
    char value;
};

void Visitor();
void VisitAll(void* self, const ByteArgument* argument, void (*visit)());

void VisitWithByte(void* self, char value)
{
    ByteArgument argument;
    argument.value = value;
    VisitAll(self, &argument, Visitor);
}
#endif

#ifdef SET_CALLBACK
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);
void* memset(void* memory, int value, unsigned long size);
extern void* registeredCallback;
extern void* registeredArgument;
extern char resetFlags[3];

void SetCallback(void* callback, void* argument)
{
    int enabled = OSDisableInterrupts();
    registeredCallback = callback;
    registeredArgument = argument;
    if (!callback)
        memset(resetFlags, 1, 3);
    OSRestoreInterrupts(enabled);
}
#endif

#ifdef INVOKE_MEMBER
struct Argument {
    void* value;
};

struct Reference {
    void* value;
};

struct Callable {
    int unknown;
    int method[3];
    void* target;
};

void ConstructReference(Reference* reference, const Argument* argument);
void InvokeMember(int* method, void** target, const Reference* argument);

void Invoke(Callable* self, void* value)
{
    Reference reference;
    Argument argument;
    argument.value = value;
    ConstructReference(&reference, &argument);
    InvokeMember(self->method, &self->target, &reference);
}
#endif

#ifdef FIND_OR_DEFAULT
extern void* globalMap;
int IsRegistered(const void* key);
bool FindInMap(void* map, const void* key, void** result);
void* GetDefault(const void* key);
void Store(void* self, void* value, void* argument);

void StoreFound(void* self, const void* key, void* argument)
{
    void* value;
    if (!IsRegistered(key)) {
        value = 0;
    } else {
        void* found = 0;
        FindInMap(globalMap, key, &found);
        value = found;
    }
    if (!value)
        value = GetDefault(key);
    Store(self, value, argument);
}
#endif

#ifdef UPDATE_FLAGGED
struct FlaggedObject {
    char unknown00[0x30];
    int registered;
    char unknown34[0x28];
    int state;
};

extern void* globalRegistry;
void RegisterObject(void* registry, FlaggedObject* object);
void UpdateBoth(int* state, FlaggedObject* object, int first, int second);
void UpdateFirst(int* state, FlaggedObject* object, int first);
#ifdef SHARED_UPDATE
// This instance uses the four argument update for the write option alone and leaves the last argument unset.
typedef void (*SingleUpdate)(int* state, FlaggedObject* object, int option);
#define UPDATE_SECOND ((SingleUpdate)UpdateBoth)
#else
void UpdateSecond(int* state, FlaggedObject* object, int second);
#define UPDATE_SECOND UpdateSecond
#endif

void UpdateByFlags(FlaggedObject* self, unsigned int flags)
{
    unsigned int readOption = (flags >> 2) & 1;
    unsigned int writeOption = (flags >> 3) & 1;
    unsigned int read = flags & 1;
    unsigned int write = (flags >> 1) & 1;
    if ((write || writeOption) && !self->registered)
        RegisterObject(globalRegistry, self);
    if (read || readOption) {
        if (write || writeOption)
            UpdateBoth(&self->state, self, readOption, writeOption);
        else
            UpdateFirst(&self->state, self, readOption);
    } else {
        UPDATE_SECOND(&self->state, self, writeOption);
    }
}
#endif

#ifdef ASSIGN_TWO_NAMES
struct TwoNamedObject {
    int unknown[3];
    Name first;
    Name second;
};

void AssignNames(TwoNamedObject* self, const Name* first, const Name* second)
{
    CopyInternedName(&self->first, *first);
    CopyInternedName(&self->second, *second);
}
#endif

#ifdef DESTROY_POOLED
#ifndef POOLED_SIZE
#define POOLED_SIZE 8
#endif
struct Pool {
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1)
    virtual void Free(void* memory, unsigned int size);
};

struct MemoryOwner {
    int unknown[4];
    Pool* pool;
};

MemoryOwner* GetMemoryOwner();

void* DestroyPooled(void* self, int deleteFlag)
{
    if (self && deleteFlag > 0 && self)
        GetMemoryOwner()->pool->Free(self, POOLED_SIZE);
    return self;
}
#endif

#ifdef DESTROY_WORD_ARRAY
struct WordArray {
    int* items;
    unsigned short count;
    unsigned short capacity;
};

struct Allocator {
    char unused;
};

void PrepareDestroy(WordArray* array);
void DestroyWord(Allocator* allocator, int item);
void FreeWords(Allocator* allocator, int* items);
void FreeObject(void* object);

static inline void FreeStorage(WordArray* self)
{
    if (self->items) {
        self->count = 0;
        Allocator allocator;
        FreeWords(&allocator, self->items);
        self->items = 0;
    }
    self->capacity = 0;
}

WordArray* DestroyArray(WordArray* self, int deleteFlag)
{
    if (self) {
        PrepareDestroy(self);
        Allocator allocator;
        int i;
        int count = self->count;
        for (i = 0; i < count; i++)
            DestroyWord(&allocator, self->items[(unsigned short)i]);
        FreeStorage(self);
        if (self)
            FreeStorage(self);
        if (deleteFlag > 0)
            FreeObject(self);
    }
    return self;
}
#endif
}
