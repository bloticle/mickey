// Build an object for a time range. When the new object carries counted data, a
// copy limited to the same range replaces it and the cached index is reset.
#include "ReferenceCount.h"

struct CountedObject {
    virtual void Destroy(int mode);
    virtual void DeleteSelf();
    unsigned references;

    void Retain() { IncrementReference(references); }
    void Release() {
        if (DecrementReference(references) == 0)
            DeleteSelf();
    }
};
struct CountedPointer {
    CountedObject* target;

    void Set(CountedObject* object) {
        if (target != object) {
            if (target)
                target->Release();
            target = object;
            if (object)
                object->Retain();
        }
    }
};
struct RangedObject {
    char unknown00[28];
    CountedPointer data;
    unsigned lastIndex;

    void SetData(CountedObject* object) {
        data.Set(object);
        lastIndex = 0;
    }
};

extern "C" {
RangedObject* CreateBase(RangedObject* source, float begin, float end);
void CopyRange(CountedPointer* out, CountedObject* data, float begin, float end);

RangedObject* CreateForRange(RangedObject* source, float begin, float end)
{
    RangedObject* object = CreateBase(source, begin, end);
    CountedObject* data = source->data.target;
    if (data) {
        CountedPointer copy;
        CopyRange(&copy, data, begin, end);
        object->SetData(copy.target);
        CountedObject* temporary = copy.target;
        if (temporary)
            temporary->Release();
    }
    return object;
}
}
