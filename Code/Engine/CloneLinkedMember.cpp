// Copy step of a clone: copy the base members, then retain the object that
// the source reports through a virtual accessor. Classes are unidentified.
#include "Containers/SharedLink.h"

class CloneSource {
public:
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual SharedObject* GetLinkedObject();
};

struct CloneTarget {
    char base[0x24];
    SharedLink linked;
};

extern "C" {
void CopyBase(CloneTarget* self, CloneSource* source);

void CopyMembers(CloneTarget* self, CloneSource* source)
{
    CopyBase(self, source);
    self->linked = source->GetLinkedObject();
}
}
