#pragma once
#include "Components/ComponentProperties.h"

struct Health : ComponentProperties {
    char unknown2C[4];
    unsigned char flags;
    unsigned char state;
    char reserved32[0x44-0x32];
    float health;
};
struct QueryRegistry { char reserved[0x10]; PropertyDescriptor* descriptor; };
