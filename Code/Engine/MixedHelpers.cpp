// Short helpers that retail compiled several times. They are grouped because they repeat, not because they shared a file.
// One body per define. Owners are unknown, so the names describe behaviour and unnamed fields stay generic.
#include "Name.h"
#include "ReferenceCount.h"

extern "C" {
#define SLOT(n) virtual void Slot##n();

#ifdef CYCLE_TIME
extern const float Zero;
extern const float DefaultTime;
double fmod(double value, double divisor);
double floor(double value);

// Maps a time onto [first, last] according to the cycle mode.
inline float Wrap(float value, float divisor)
{
    return fmod(value, divisor);
}

float CycleTime(int mode, float time, float length, float first, float last)
{
    switch (mode) {
    case 0:
        return time + first;
    case 1:
        return time + (last - length);
    case 2:
        return first + time * (last - first) / length;
    case 3: {
        float range = last - first;
        if (range > Zero)
            return Wrap(time, range);
        return first;
    }
    case 4: {
        float range = last - first;
        if (range > Zero) {
            float cycles = time / range;
            float whole = floor(cycles);
            float part = cycles - whole;
            if ((unsigned)whole & 1)
                return last - part;
            return part;
        }
        return first;
    }
    }
    return DefaultTime;
}
#endif

#ifdef MATCHES_EITHER_OWNER
void* GetFirstOwner(void* object);
void* GetSecondOwner(void* object);
bool FirstMatches(void* owner);
bool SecondMatches(void* owner);

bool MatchesOwner(void* object, int expectNone)
{
    if (!object)
        return false;
    void* first = GetFirstOwner(object);
    void* second = GetSecondOwner(object);
    if (!first && !second)
        return expectNone == 0;
    bool matches = first && FirstMatches(first);
    return matches || (second && SecondMatches(second));
}
#endif

#ifdef FIND_THEN_USE
struct SearchRoot {
    char unknown[0x288];
    void* table;
};
struct SearchOwner {
    char unknown[0x78];
    SearchRoot* root;
};
void* FindEntry(void* table, int kind, int index);
void UseEntry(void* entry, SearchOwner* owner);

void FindAndUse(void*, SearchOwner* owner)
{
    void* entry = FindEntry(owner->root->table, 0x30, 0);
    if (entry)
        UseEntry(entry, owner);
}
#endif

#ifdef PASS_DYNAMIC_CAST
struct RuntimeType {
    const char* name;
    const RuntimeType* base;
};
struct TypedObject {
    SLOT(0) SLOT(1)
    virtual const RuntimeType* GetRuntimeType();

    bool IsKindOf(const RuntimeType* type)
    {
        for (const RuntimeType* own = GetRuntimeType(); own; own = own->base)
            if (own == type)
                return true;
        return false;
    }
};
struct FlagSource {
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45)
    virtual void GetFlag(bool* flag);
};
extern const RuntimeType targetType;
void SetFlag(TypedObject* object, bool flag);

inline TypedObject* DynamicCast(const RuntimeType* type, TypedObject* object)
{
    if (!object)
        return 0;
    if (object->IsKindOf(type))
        return object;
    return 0;
}

void PassFlag(FlagSource* source, TypedObject* object)
{
    TypedObject* target = DynamicCast(&targetType, object);
    bool flag;
    source->GetFlag(&flag);
    SetFlag(target, flag);
}
#endif

#ifdef CONSTRUCT_NAMED
extern const void* const baseDispatch[];
extern const void* const derivedDispatch[];
extern unsigned liveObjects;
struct NamedObject {
    const void* dispatch;
    unsigned references;
    Name first;
    Name second;
};

inline void ConstructBase(NamedObject* object)
{
    object->dispatch = baseDispatch;
    object->references = 0;
    IncrementReference(liveObjects);
}

NamedObject* ConstructNamed(NamedObject* object, const Name& name)
{
    ConstructBase(object);
    object->dispatch = derivedDispatch;
    object->first.text = emptyName;
    object->second.text = emptyName;
    CopyInternedName(&object->second, name);
    return object;
}
#endif

#ifdef CONSTRUCT_DERIVED_AT_0C
extern const void* const derivedDispatch[];
struct DerivedObject {
    int unknown[3];
    const void* dispatch;
};
void ConstructBase(DerivedObject* object);

DerivedObject* ConstructDerived(DerivedObject* object)
{
    ConstructBase(object);
    object->dispatch = derivedDispatch;
    return object;
}
#endif
}
