#pragma once
#include "Components/ComponentProperties.h"

struct Health : ComponentProperties {
    char unknown2C[4];
    unsigned char flags;
    unsigned char state;
    char reserved32[0x44-0x32];
    float health;
};
struct QueryRegistry {
    PropertyDescriptor* health;
    char unknown04[8];
    PropertyDescriptor* lives;
    PropertyDescriptor* descriptor;
};
