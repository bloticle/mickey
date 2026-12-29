// Gamebryo NiObject::LinkObject single NiPointer member pattern (DOL, 220 B).
#include "Containers/RetainedPointer.h"

struct NiStream {
    virtual void Pad00() = 0; virtual void Pad04() = 0; virtual void Pad08() = 0; virtual void Pad0C() = 0;
    virtual void Pad10() = 0; virtual void Pad14() = 0; virtual void Pad18() = 0; virtual void Pad1C() = 0;
    virtual void Pad20() = 0; virtual void Pad24() = 0; virtual void Pad28() = 0; virtual void Pad2C() = 0;
    virtual void Pad30() = 0; virtual void Pad34() = 0;
#ifdef VSLOT_48
    virtual void Pad38() = 0; virtual void Pad3C() = 0;
#endif
    virtual RetainedObject* GetObjectFromLinkID() = 0; // +0x40 (or +0x48)
};

struct LinkHost {
    char pad[MEMBER_OFF];
    RetainedPointer member;
};

extern "C" {
void BaseLinkObject(LinkHost* self, NiStream* stream);

void Entry(LinkHost* self, NiStream* stream) {
    BaseLinkObject(self, stream);
    RetainedObject* obj = stream->GetObjectFromLinkID();
    if (self->member.object != obj) {
        if (self->member.object) {
            self->member.object->Release();
        }
        self->member.object = obj;
        if (obj) {
            obj->Retain();
        }
    }
}
}
