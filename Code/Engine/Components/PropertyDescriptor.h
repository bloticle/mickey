#pragma once
#include "Name.h"

struct PropertyDescriptor {
    virtual void Destroy(int mode);
    Name fields[4];
    unsigned unknown14;
};

extern "C" PropertyDescriptor* DestroyDescriptor(PropertyDescriptor*, int);
