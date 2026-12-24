// Short comparisons, lookups and forwarding calls that retail compiled more than once.
// One body per define. Owners are unknown, so the names describe behaviour and unnamed fields stay generic.
#include "VirtualSlots.h"

extern "C" {
#ifdef QUERY_INTERFACE_AT_08
struct FirstPart { int words[2]; };
struct Interface { int word; };
struct Object : FirstPart, Interface { };
Object* GetObject();
int Query(Interface* part);

int QueryInterface()
{
    Interface* part = GetObject();
    if (!part)
        return 0;
    return Query(part);
}
#endif

#ifdef PAGED_LOOKUP
struct Slot { int words[2]; };
struct PagedArray {
    unsigned next;
    unsigned pageCount;
    int unknown;
    Slot** pages;
};
void AddPage(PagedArray* array, unsigned page);

Slot* GetNextSlot(PagedArray* array)
{
    unsigned page = array->next >> 10;
    if (page >= array->pageCount)
        AddPage(array, page);
    return &array->pages[page][array->next & 0x3FF];
}
#endif

#ifdef RESET_ROTATION
struct Rotation { int words[4]; };
extern const Rotation initialRotation;
extern Rotation currentRotation;
extern bool rotationChanged;

void ResetRotation()
{
    currentRotation = initialRotation;
    rotationChanged = false;
}
#endif

#ifdef DIFFERS_FOUR_WORDS
struct Value { unsigned words[4]; };

bool Differs(const Value* left, const Value* right)
{
    return left->words[0] != right->words[0] || left->words[1] != right->words[1]
        || left->words[2] != right->words[2] || left->words[3] != right->words[3];
}
#endif

#ifdef EQUALS_KEY
struct Key {
    unsigned short kind;
    unsigned first;
    unsigned second;
};

bool KeysEqual(const Key* left, const Key* right)
{
    return left->kind == right->kind && left->first == right->first && left->second == right->second;
}
#endif

#ifdef FORWARD_WITH_BYTE
struct Tag { char value; };
struct Object {
    int unknown;
    int size;
};
void Forward(Object* object, int first, int size, const Tag* tag);

void ForwardWithByte(Object* object, const Tag* source)
{
    Tag tag;
    tag.value = source->value;
    Forward(object, 0, object->size, &tag);
}
#endif

#ifdef TAKE_NEXT
struct Node {
    int unknown;
    Node* next;
};
Node* FindNode(void* list);
void UseNode(void* list, Node* node);

Node* TakeNext(void* list)
{
    Node* node = FindNode(list);
    if (node) {
        node = node->next;
        UseNode(list, node);
    }
    return node;
}
#endif

#ifdef CONVERT_THEN_APPLY
void Prepare(void* self, void* first, void* second);
void* Convert(void* value);
void Apply(void* self, void* value);

void PrepareAndApply(void* self, void* first, void* second)
{
    Prepare(self, first, second);
    Apply(self, Convert(second));
}
#endif

#ifdef ADD_IF_MISSING
struct Owner {
    char unknown[0x14];
    int keys;
};
int FindKey(int* keys, const unsigned short* key);
void AddKey(int* keys, const unsigned short* key);

void AddIfMissing(Owner* owner, unsigned short key)
{
    if (FindKey(&owner->keys, &key) == -1)
        AddKey(&owner->keys, &key);
}
#endif

#ifdef TEXT_ALIGNMENT
struct Alignment {
    int size;
    int count;
};

void GetAlignment(void*, const char* text, Alignment* alignment)
{
    if (*text) {
        alignment->count = 1;
        alignment->size = 8;
    } else {
        alignment->count = 0;
        alignment->size = 0;
    }
}
#endif

#ifdef REGISTER_AFTER_RESET
extern char resetRecord[];
extern char record[];
extern const char textPool[];
extern char registryHead[];
void ResetRecord(void* record);
void Register(void* record, const char* name, void* registry);

void RegisterAfterReset()
{
    ResetRecord(resetRecord);
    Register(record, textPool + NAME_OFFSET, registryHead);
}
#endif

#ifdef ALLOCATE_SIZED
struct SizedObject {
    int unknown;
    unsigned short size;
};
struct Heap {
    virtual void Unknown0();
    virtual SizedObject* Allocate(int size);
};
struct MemoryRouter {
    int unknown0[4];
    Heap* heap;
};
MemoryRouter* GetMemoryRouter();

SizedObject* AllocateSized(int size)
{
    SizedObject* object = GetMemoryRouter()->heap->Allocate(size);
    object->size = size;
    return object;
}
#endif

#ifdef HOLD_CREATED
struct Counted {
    int unknown[2];
    int references;
};
Counted* Create(void* first, void* second);

void HoldCreated(Counted** self, void* first, void* second)
{
    Counted* object = Create(first, second);
    *self = object;
    object->references++;
}
#endif

#ifdef PUSH_FOUND
struct Owner {
    int unknown;
    void* target;
};
void* Find(Owner* owner);
void* GetContents(void* found);
void Push(void* target, void* contents);

void PushFound(Owner* owner)
{
    void* found = Find(owner);
    if (found)
        Push(owner->target, GetContents(found));
}
#endif

#ifdef HAS_ENTRY
struct Object {
    int unknown;
    int key;
};
void* GetTable(Object* object);
int FindEntry(void* table, int key);

bool HasEntry(Object* object)
{
    return FindEntry(GetTable(object), object->key) != 0;
}
#endif

#ifdef TWO_CALLS_ON_MEMBER
struct Object {
    int unknown[4];
    void* member;
};
void FirstCall(void* member);
void SecondCall(void* member);

bool CallBoth(Object* object)
{
    FirstCall(object->member);
    SecondCall(object->member);
    return true;
}
#endif

#ifdef THREE_CALLS_ON_SELF
void FirstCall(void* self);
void SecondCall(void* self);
void ThirdCall(void* self);

void CallAll(void* self)
{
    FirstCall(self);
    SecondCall(self);
    ThirdCall(self);
}
#endif

#ifdef THREE_CALLS
void FirstCall();
void SecondCall();
void ThirdCall();

void CallAll()
{
    FirstCall();
    SecondCall();
    ThirdCall();
}
#endif

#ifdef USE_MEMBER_AT_0C
struct Object {
    int unknown[3];
    int member;
};
Object* Resolve(void* self);
void Use(int* member, void* argument);

void ResolveAndUse(void* self, void* argument)
{
    Use(&Resolve(self)->member, argument);
}
#endif

#ifdef MATCHES_TEXT
extern const char expectedText[];
int CompareText(const char* left, const char* right);

bool MatchesText(void*, const char* text)
{
    return CompareText(text, expectedText) == 0;
}
#endif

#ifdef TAKE_RESTART
struct Object {
    char unknown[FLAG_OFFSET];
    bool restart;
};
struct Request {
    int unknown[2];
    int index;
};

int TakeIndex(Object* object, void*, const Request* request)
{
    if (object->restart) {
        object->restart = false;
        return -2;
    }
    if (request)
        return request->index;
    return -1;
}
#endif

#ifdef RUN_ON_GLOBAL
extern char globalObject[];
void Run(void* object);

bool RunOnGlobal()
{
    Run(globalObject);
    return true;
}
#endif
}
