#include "ReferenceCount.h"

// Initial assignment only. These constructors do not release a previous target.
extern "C" ReferenceSlot* InitLink(ReferenceSlot* slot, ReferenceTarget* target) {
    slot->target = target;
    if (target)
        IncrementReference(target->references);
    return slot;
}
