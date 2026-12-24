// Copy an interpolator for a time range, replacing its key data with a trimmed copy.
#include "Containers/RetainedPointer.h"

struct DataPointer {
    RetainedObject* object;

    DataPointer(RetainedObject* target) : object(target)
    {
        if (object)
            object->Retain();
    }
    DataPointer(const DataPointer& other) : object(other.object)
    {
        if (object)
            object->Retain();
    }
    // Called explicitly: a destructor would add an out-of-line copy to this unit.
    void Release()
    {
        if (object)
            object->Release();
    }
    operator RetainedObject*() const { return object; }
    DataPointer& operator=(RetainedObject* target)
    {
        if (object != target) {
            if (object)
                object->Release();
            object = target;
            if (object)
                object->Retain();
        }
        return *this;
    }
};

struct KeyedInterpolator {
    char base[0x24];
    DataPointer data;
};

extern "C" {
KeyedInterpolator* fn_803E5FB8(KeyedInterpolator* source, float start, float end);
DataPointer CopyDataRange(RetainedObject* data, float start, float end);
void ResetData(KeyedInterpolator* interpolator);

KeyedInterpolator* CopyRange(KeyedInterpolator* source, float start, float end)
{
    KeyedInterpolator* copy = fn_803E5FB8(source, start, end);
    if (source->data.object != 0) {
        DataPointer trimmed = CopyDataRange(source->data.object, start, end);
        copy->data = (RetainedObject*)trimmed;
        ResetData(copy);
        trimmed.Release();
    }
    return copy;
}
}
