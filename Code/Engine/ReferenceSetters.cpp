// Replace a counted object held in a member, a table slot or an output reference.
// Owners are not identified yet; each unit supplies the offset of the member it replaces.
#include "ReferenceCount.h"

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

    void Assign(CountedObject* target) {
        if (object != target) {
            if (object)
                object->Release();
            object = target;
            if (object)
                object->Retain();
        }
    }
    void Assign(const ObjectRef& other) {
        if (object != other.object) {
            if (object)
                object->Release();
            object = other.object;
            if (object)
                object->Retain();
        }
    }
};

#ifdef SET_MEMBER
struct Owner {
    char fields[MEMBER_OFFSET];
    ObjectRef member;
};

extern "C" void SetMember(Owner* owner, CountedObject* target)
{
    owner->member.Assign(target);
}
#endif

#ifdef FIND_REFERENCE
struct MapEntry {
    MapEntry* next;
    unsigned key;
    ObjectRef value;
};

struct ReferenceMap {
    const void* dispatch;
    unsigned bucketCount;
    MapEntry** buckets;
};

extern "C" bool FindReference(const ReferenceMap* map, unsigned key, ObjectRef* result)
{
    MapEntry* entry = map->buckets[key % map->bucketCount];
    while (entry) {
        if (key == entry->key) {
            result->Assign(entry->value);
            return true;
        }
        entry = entry->next;
    }
    return false;
}
#endif
