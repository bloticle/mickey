#pragma once
#include "Name.h"

struct ComponentProperties;
struct PropertyValue;

struct PropertyDescriptor {
    virtual void Destroy(int mode) = 0;
    virtual PropertyValue* CreateValue() = 0;
    virtual int HasAccessor() = 0;
    virtual void CopyPropertyValue(ComponentProperties* dest, ComponentProperties* source) = 0;
    virtual PropertyValue* Access(ComponentProperties*) = 0;
    virtual const Name* PrimitiveType() = 0;
    virtual int IsArray() = 0;
    virtual void ReadDefault(void*) = 0;

    Name fields[4];
    unsigned char externalAsset;
    char unknown15[3];
};

extern "C" PropertyDescriptor* DestroyDescriptor(PropertyDescriptor*, int);
