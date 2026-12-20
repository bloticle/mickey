#pragma once
#include "Entities/EntityHandle.h"

// Only the eight-byte displacement to the entity interface is established.
struct EntityBase {
    virtual void Destroy() = 0;
    unsigned references;
};
struct JPSGeneralEntity : EntityBase, EntityView {};
