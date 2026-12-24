// Intrusive reference-counted object and the smart pointer that owns it.
// Only the first two words and the second virtual slot are established.
#pragma once
#include "ReferenceCount.h"

class SharedObject {
public:
    virtual void Destroy(int deleting);
    virtual void DeleteThis();

    unsigned references;

    void AddReference() { IncrementReference(references); }
    void Release()
    {
        if (DecrementReference(references) == 0)
            DeleteThis();
    }
};

class SharedLink {
public:
    SharedObject* target;

    SharedLink(SharedObject* object = 0) : target(object)
    {
        if (target)
            target->AddReference();
    }
    SharedLink(const SharedLink& other) : target(other.target)
    {
        if (target)
            target->AddReference();
    }
    ~SharedLink()
    {
        if (target)
            target->Release();
    }

    SharedLink& operator=(const SharedLink& other)
    {
        if (target != other.target) {
            if (target)
                target->Release();
            target = other.target;
            if (target)
                target->AddReference();
        }
        return *this;
    }
    SharedLink& operator=(SharedObject* object)
    {
        if (target != object) {
            if (target)
                target->Release();
            target = object;
            if (target)
                target->AddReference();
        }
        return *this;
    }
    bool operator!=(SharedObject* object) const
    {
        bool different = target != object;
        return different;
    }
};
