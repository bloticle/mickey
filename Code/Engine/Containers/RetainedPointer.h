#pragma once
#include "ReferenceCount.h"

// Object with the reference count at +4 and a release function in its second virtual slot.
struct RetainedObject {
    virtual ~RetainedObject();
    virtual void DeleteThis();

    unsigned references;

    void Retain() { IncrementReference(references); }
    void Release()
    {
        if (DecrementReference(references) == 0)
            DeleteThis();
    }
};

// Pointer that adjusts the count when it is copied or assigned. The destructor is left out
// because the compiler would emit a second copy of it; owners call Release explicitly.
struct RetainedPointer {
    RetainedObject* object;

    RetainedPointer() : object(0) {}
    RetainedPointer(RetainedObject* target) : object(target) { Retain(); }
    RetainedPointer(const RetainedPointer& other) : object(other.object) { Retain(); }

    RetainedPointer& operator=(const RetainedPointer& other)
    {
        if (object != other.object) {
            Release();
            object = other.object;
            Retain();
        }
        return *this;
    }

    bool operator!=(RetainedObject* other) const
    {
        bool different = object != other;
        return different;
    }

    // Assign from a counted temporary and then drop the temporary's reference.
    void Take(const RetainedPointer& temporary)
    {
        *this = temporary;
        temporary.Release();
    }

    void Retain()
    {
        if (object)
            object->Retain();
    }
    void Release() const
    {
        if (object)
            object->Release();
    }
};
