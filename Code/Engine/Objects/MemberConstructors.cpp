// Constructors that run a base constructor, install dispatch tables and set a few members.
// One body per define and one unit per class. The classes are unknown, so every
// name describes the layout that the code shows and nothing more.
#include "Containers/SharedLink.h"

extern "C" {
void ConstructBase(void* self);
void ConstructMember(void* member);

struct Color {
    float r, g, b, a;

    void Set(const Color& other)
    {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
    }
};
struct Point {
    float x, y, z;

    void Set(const Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
struct Flag {
    bool value;

    void Set(const Flag& other) { value = other.value; }
};

#ifdef ConstructCleared
struct ClearedObject {
    const void* dispatch;
    unsigned references;
    int field08;
    int field0C;
    int field10;
    bool field14;
};
extern const void* const Dispatch[];

ClearedObject* ConstructCleared(ClearedObject* self)
{
    ConstructBase(self);
    self->dispatch = Dispatch;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field14 = false;
    return self;
}
#endif

#if defined(ConstructFromColor) || defined(ConstructDefaultColor)
struct ColorObject {
    const void* dispatch;
    char unknown04[0x20];
    Color color;
};
extern const void* const Dispatch[];
extern Color DefaultColor;
void UpdateColor(ColorObject* self);
#endif

#ifdef ConstructFromColor
ColorObject* ConstructFromColor(ColorObject* self, const Color* color)
{
    ConstructBase(self);
    self->dispatch = Dispatch;
    self->color = *color;
    UpdateColor(self);
    return self;
}
#endif

#ifdef ConstructDefaultColor
ColorObject* ConstructDefaultColor(ColorObject* self)
{
    ConstructBase(self);
    self->dispatch = Dispatch;
    self->color.Set(DefaultColor);
    return self;
}
#endif

#ifdef ConstructFlagged
// A base of 0x30 bytes followed by a value copied from a global default and a flag.
struct FlaggedObject {
    const void* dispatch;
    char unknown04[0x2c];
    VALUE_TYPE value;
#ifdef HAS_FLAG
    bool flag;
#endif
};
extern const void* const Dispatch[];
#ifdef CONSTANT_DEFAULT
extern const VALUE_TYPE DefaultValue;
#else
extern VALUE_TYPE DefaultValue;
#endif

FlaggedObject* ConstructFlagged(FlaggedObject* self)
{
    ConstructBase(self);
    self->dispatch = Dispatch;
    self->value.Set(DefaultValue);
#ifdef HAS_FLAG
    self->flag = false;
#endif
    return self;
}
#endif

#ifdef ConstructWithDictionary
struct Dictionary {
    char unknown00[0x1c];
    const char* dispatch;
};
struct DictionaryOwner {
    char unknown00[0xc];
    const char* dispatch;
    const char* secondDispatch;
    char unknown14[0x24];
    Dictionary dictionary;
};
extern const char Dispatch[];
void ConstructOwnerBase(DictionaryOwner* self, void* first, void* second, void* third);
void ConstructDictionary(Dictionary* self);
void AttachDictionary(Dictionary* self, DictionaryOwner* owner, void* first, void* third);

DictionaryOwner* ConstructWithDictionary(DictionaryOwner* self, void* first, void* second, void* third)
{
    ConstructOwnerBase(self, first, second, third);
    ConstructDictionary(&self->dictionary);
    self->dispatch = Dispatch;
    self->secondDispatch = Dispatch + 0x14;
    self->dictionary.dispatch = Dispatch + 0xc4;
    AttachDictionary(&self->dictionary, self, first, third);
    return self;
}
#endif

#ifdef ConstructScalePair
struct ScalePair {
    const void* dispatch;
    char unknown04[0x94];
    float first;
    float second;
};
extern const void* const Dispatch[];
extern const float DefaultScale;

ScalePair* ConstructScalePair(ScalePair* self)
{
    ConstructBase(self);
    self->dispatch = Dispatch;
    self->first = DefaultScale;
    self->second = DefaultScale;
    return self;
}
#endif

#ifdef ConstructSizedRecord
struct SizedRecord {
    int key;
    float value;
    int field08;
    int field0C;
    int field10;
    int field14;
    int field18;
    int field1C;
    int kind;
};

SizedRecord* ConstructSizedRecord(SizedRecord* self, int key, float value)
{
    self->key = key;
    self->value = value;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field14 = 0;
    self->field18 = 0;
    self->field1C = 0;
    self->kind = 6;
    return self;
}
#endif

#if defined(ConstructEmptyArrayOwner) || defined(ConstructEmptyLink)
// The null target goes through the shared retain helper, so an increment that can
// never run survives in retail.
inline void AssignTarget(ReferenceSlot* slot, ReferenceTarget* target)
{
    slot->target = target;
    if (slot->target)
        IncrementReference(slot->target->references);
}
#endif

#ifdef ConstructEmptyArrayOwner
struct EmptyArrayOwner {
    ReferenceSlot link;
    int first;
    int second;
    bool flag;
    short count;
};

EmptyArrayOwner* ConstructEmptyArrayOwner(EmptyArrayOwner* self)
{
    AssignTarget(&self->link, 0);
    self->first = 0;
    self->second = 0;
    self->flag = false;
    self->count = 0;
    return self;
}
#endif

#ifdef ConstructEmptyLink
struct ActiveLink {
    ReferenceSlot link;
    bool active;
};

ActiveLink* ConstructEmptyLink(ActiveLink* self)
{
    AssignTarget(&self->link, 0);
    self->active = true;
    return self;
}
#endif

#ifdef ResetRange
struct Range {
    int unknown00;
    int first;
    short limit;
    int second;
    char member[4];
};

void ResetRange(Range* self)
{
    ConstructMember(self->member);
    self->first = 0;
    self->limit = 0x7fff;
    self->second = 0;
}
#endif

#ifdef ConstructPointer
struct Pointer {
    void* target;
};
void AddReference(void* target);

Pointer* ConstructPointer(Pointer* self, void* target)
{
    if (target != 0)
        AddReference(target);
    self->target = target;
    return self;
}
#endif

#ifdef ConstructFromArguments
struct ConstructionArguments {
    void* base;
    const int* value;
};
struct ConstructedValue {
    char base[0xc];
    int value;
};
void ConstructValueBase(void* self, void* source);

void ConstructFromArguments(ConstructedValue* self, const ConstructionArguments* arguments)
{
    ConstructValueBase(self, arguments->base);
    self->value = *arguments->value;
}
#endif

#if defined(ConstructPairFrom) || defined(CopyPair)
struct Pair {
    int first;
    int second;
};
struct PairArguments {
    const void* first;
    const void* second;
};
void ConstructFirst(void* member, const void* source);
void ConstructSecond(void* member, const void* source);
#endif

#ifdef ConstructPairFrom
Pair* ConstructPairFrom(Pair* self, const PairArguments* arguments)
{
    ConstructFirst(&self->first, arguments->first);
    ConstructSecond(&self->second, arguments->second);
    return self;
}
#endif

#ifdef CopyPair
Pair* CopyPair(Pair* self, const Pair* other)
{
    ConstructFirst(&self->first, &other->first);
    ConstructSecond(&self->second, &other->second);
    return self;
}
#endif

#ifdef CopyFiveFloats
struct FiveFloats {
    float first, second, third, fourth, fifth;
};

void CopyFiveFloats(FiveFloats* self, const FiveFloats* other)
{
    *self = *other;
}
#endif
}
