// Default constructor of a counted pointer. Assigning the null target goes through
// the shared retain helper, so a branch that can never run survives in retail.
#include "ReferenceCount.h"

inline void Assign(ReferenceSlot* slot, ReferenceTarget* target)
{
    slot->target = target;
    if (slot->target)
        IncrementReference(slot->target->references);
}

extern "C" ReferenceSlot* InitNullReference(ReferenceSlot* slot)
{
    Assign(slot, 0);
    return slot;
}
