#pragma once
#include "Name.h"

struct ComponentProperties;
struct PropertyValue;

struct PropertyDescriptor {
    virtual void Destroy(int mode) = 0;
    virtual PropertyValue* CreateValue() = 0;
    virtual int HasAccessor() = 0;
    virtual void Unknown14() = 0;
    virtual PropertyValue* Access(ComponentProperties*) = 0;
    virtual void Unknown1C() = 0;
    virtual int IsArray() = 0;
    virtual void ReadDefault(void*) = 0;

    Name fields[4];
    unsigned unknown14;
};

extern "C" PropertyDescriptor* DestroyDescriptor(PropertyDescriptor*, int);
