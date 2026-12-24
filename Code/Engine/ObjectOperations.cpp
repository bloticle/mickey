// Copy, forwarding and registration helpers for engine classes that are not named yet.
// Field offsets and table slots come from the retail accesses.
#include "ReferenceCount.h"

#ifdef COPY_MEMBERS
class CountedObject {
public:
    virtual ~CountedObject();
    virtual void DeleteThis();
    unsigned references;

    void Retain() { IncrementReference(references); }
    void Release() {
        if (DecrementReference(references) == 0)
            DeleteThis();
    }
};

struct ObjectRef {
    CountedObject* object;

    ObjectRef& operator=(const ObjectRef& other) {
        if (object != other.object) {
            if (object)
                object->Release();
            object = other.object;
            if (object)
                object->Retain();
        }
        return *this;
    }
};

struct SourceObject {
    char base[0xC];
    float values[4];
    ObjectRef member;
    int state;
};

extern "C" {
void CopyBase(const SourceObject* source, SourceObject* target);

void CopyMembers(const SourceObject* source, SourceObject* target)
{
    CopyBase(source, target);
    target->values[0] = source->values[0];
    target->values[1] = source->values[1];
    target->values[2] = source->values[2];
    target->values[3] = source->values[3];
    target->member = source->member;
    target->state = source->state;
}
}
#endif

#define SLOTS4(n) virtual void Slot##n##0(); virtual void Slot##n##1(); virtual void Slot##n##2(); virtual void Slot##n##3();
#define SLOTS16(n) SLOTS4(n##0) SLOTS4(n##1) SLOTS4(n##2) SLOTS4(n##3)

#ifdef FORWARD_LOOKUP
class LookupObject {
public:
    SLOTS16(0)
    SLOTS16(1)
    SLOTS16(2)
    SLOTS16(3)
    SLOTS16(4)
    virtual void Slot80();
    virtual void* Find(int index);
};

extern "C" {
int Process(LookupObject* object, void* found, void* first, void* second, void* third, float amount);

int ForwardLookup(LookupObject* object, void*, void* first, void* second, void* third, float amount)
{
    return Process(object, object->Find(0), first, second, third, amount);
}
}
#endif

#ifdef SAVE_WITH_MEMBER
extern "C" {
void SaveBase(void* object, void* stream);
void SaveMember(void* stream, void* member);

void SaveObject(char* object, void* stream)
{
    SaveBase(object, stream);
    SaveMember(stream, object + 0x34);
}
}
#endif

#ifdef VISIT_CHILDREN
struct ChildList {
    void** items;
    unsigned count;
};

struct Container {
    char base[0x30];
    char first[0xC];
    char second[0xC];
    ChildList* children;
};

extern "C" {
void VisitBase(Container* container);
void VisitMember(void* member);
void VisitChild(void* child);

void VisitContainer(Container* container)
{
    VisitBase(container);
    VisitMember(container->first);
    VisitMember(container->second);
    if (container->children) {
        unsigned count = container->children->count;
        for (unsigned i = 0; i < count; i++) {
            void* child = container->children->items[i];
            if (child)
                VisitChild(child);
        }
    }
}
}
#endif

#ifdef REGISTER_HANDLERS
typedef void (*Handler)();
extern "C" {
extern Handler Table0[];
extern Handler Table1[];
extern Handler Table2[];
extern Handler Table3[];
extern Handler Table4[];
extern Handler Table5[];
extern Handler Table6[];
extern Handler Table7[];
extern Handler Table8[];
void Handler0();
void Handler1();
void Handler2();
void Handler3();
void Handler4();
void Handler5();
void Handler6();
void Handler7();
void Handler8();

void RegisterHandlers(int row, int column)
{
    Table0[row * 6 + column] = Handler0;
    Table1[row * 6 + column] = Handler1;
    Table2[row * 6 + column] = Handler2;
    Table3[row * 6 + column] = Handler3;
    Table4[row * 6 + column] = Handler4;
    Table5[row * 6 + column] = Handler5;
    Table6[row * 6 + column] = Handler6;
    Table7[row * 6 + column] = Handler7;
    Table8[row * 6 + column] = Handler8;
}
}
#endif

#ifdef REMOVE_LISTED
struct ListNode {
    void* value;
    ListNode* next;
    ListNode* previous;
};

struct NodeList {
    ListNode* head;
    ListNode* tail;
};

struct Allocator {
    char state;
};

extern "C" {
extern NodeList ActiveList;
void PrepareRemoval(void* value);
void FreeNode(Allocator* allocator, ListNode* node);

void RemoveListed(void* value)
{
    PrepareRemoval(value);
    for (ListNode* node = ActiveList.head; node; node = node->next) {
        if (node->value == value) {
            if (node == ActiveList.head) {
                ActiveList.head = ActiveList.head->next;
                if (ActiveList.head)
                    ActiveList.head->previous = 0;
            } else {
                node->previous->next = node->next;
            }
            if (node == ActiveList.tail) {
                ActiveList.tail = ActiveList.tail->previous;
                if (ActiveList.tail)
                    ActiveList.tail->next = 0;
            } else {
                node->next->previous = node->previous;
            }
            Allocator allocator;
            FreeNode(&allocator, node);
            break;
        }
    }
}
}
#endif

#ifdef READ_NAMED_VALUE
extern "C" {
extern const char Messages[];
const char* GetText(void* state, int index);
int LookUpValue(const char* text);
int ReportArgument(void* state, const char* message, int index, void* context);

int ReadNamedValue(void* state, int index, int* result, void* context)
{
    const char* text = GetText(state, index);
    if (!text)
        return ReportArgument(state, Messages + 0x5770, index, context);
    *result = LookUpValue(text);
    if (*result == -1)
        return ReportArgument(state, Messages + 0x57FE, index, context);
    return 1;
}
}
#endif

#ifdef REGISTER_CLASS
struct ClassInfo {
    const char* name;
    void* (*finish)(void*);
    void (*cleanup)(void*);
    const void* dispatch;
};

inline void* operator new(unsigned long, void* memory) { return memory; }

extern "C" {
extern char ClassStorage[];
extern const char ParentClass[];
extern const char ClassName[];
extern const char ClassMembers[];
extern const char ObjectDispatch[];
extern ClassInfo TypeInfo;
void* FinishObject(void* memory);
void CleanupObject(void* object);
void ConstructClass(void* storage, const char* name, const void* parent, int size, int interfaces, int interfaceCount,
    int enums, int enumCount, const void* members, int memberCount, int defaults, int attributes, int flags, int version);

struct ProbeObject {
    const void* dispatch;
    ProbeObject() : dispatch(ObjectDispatch) {}
};

void RegisterClass()
{
    ConstructClass(ClassStorage, ClassName, ParentClass, 20, 0, 0, 0, 0, ClassMembers, 1, 0, 0, 0, 1);
    __declspec(align(16)) char buffer[20];
    new (buffer) ProbeObject;
    TypeInfo.name = ClassName;
    TypeInfo.finish = FinishObject;
    TypeInfo.cleanup = CleanupObject;
    TypeInfo.dispatch = *(const void**)buffer;
}
}
#endif

