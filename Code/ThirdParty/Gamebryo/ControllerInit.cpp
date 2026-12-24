// Construct an object that retains the data block it is given and then resets itself.
#include "Containers/RetainedPointer.h"

struct DataOwner {
    const void* dispatch;
    int base[8];
    RetainedPointer data;
};

extern "C" {
extern const void* const OwnerDispatch[];
void ConstructBase(DataOwner* owner);
void ResetOwner(DataOwner* owner);

DataOwner* ConstructOwner(DataOwner* owner, RetainedObject* data)
{
    ConstructBase(owner);
    owner->dispatch = OwnerDispatch;
    owner->data.object = data;
    owner->data.Retain();
    ResetOwner(owner);
    return owner;
}
}
