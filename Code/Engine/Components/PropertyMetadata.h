#pragma once
#include "Components/ComponentProperties.h"

// Value classes share the same five metadata methods. Each concrete class
// retrieves its own descriptor through virtual slot 0x44.
extern "C" {
unsigned char ExternalAsset(PropertyValue* self) {
    return self->Descriptor()->externalAsset;
}

const Name* Description(PropertyValue* self) {
    return &self->Descriptor()->fields[3];
}

const Name* SemanticType(PropertyValue* self) {
    return &self->Descriptor()->fields[2];
}

const Name* DisplayName(PropertyValue* self) {
    return &self->Descriptor()->fields[1];
}

const Name* PropertyName(PropertyValue* self) {
    return &self->Descriptor()->fields[0];
}
}
