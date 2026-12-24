// Load, save and link steps of streamed engine classes: call the base step, then handle one member.
// The classes are unknown. Stream table slots come from the retail calls.
#include "Containers/RetainedPointer.h"

extern "C" {
#define SLOT(n) virtual void Slot##n();
struct Stream {
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8)
    virtual void LoadValue(void* value);
    SLOT(10) SLOT(11) SLOT(12)
    virtual void SaveLink(void* object);
    virtual RetainedObject* LoadLink();
};
struct StreamedObject {
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5)
    virtual bool Register(Stream* stream);
};

#ifdef REGISTER_MEMBER
struct Owner {
    char base[MEMBER_OFFSET];
    StreamedObject* member;
};
bool RegisterBase(Owner* owner, Stream* stream);

bool RegisterStreamables(Owner* owner, Stream* stream)
{
    if (!RegisterBase(owner, stream))
        return false;
    if (owner->member)
        owner->member->Register(stream);
    return true;
}
#endif

#ifdef LINK_MEMBER
struct Owner {
    char base[0xC];
    int value;
    RetainedPointer member;
};
void LinkBase(Owner* owner, Stream* stream);
void LoadMember(Stream* stream, int* value);

inline void Assign(RetainedPointer& member, RetainedObject* object)
{
    if (member.object != object) {
        member.Release();
        member.object = object;
        member.Retain();
    }
}

void LinkObject(Owner* owner, Stream* stream)
{
    LinkBase(owner, stream);
    LoadMember(stream, &owner->value);
    Assign(owner->member, stream->LoadLink());
}
#endif

#ifdef SAVE_MEMBER_LINK
struct Owner {
    char base[0x24];
    void* member;
};
void SaveBase(Owner* owner, Stream* stream);

void SaveObject(Owner* owner, Stream* stream)
{
    SaveBase(owner, stream);
    stream->SaveLink(owner->member);
}
#endif

#ifdef LOAD_FIVE_VALUES
struct Values { int values[5]; };

void LoadValues(Values* self, Stream* stream)
{
    stream->LoadValue(&self->values[0]);
    stream->LoadValue(&self->values[1]);
    stream->LoadValue(&self->values[2]);
    stream->LoadValue(&self->values[3]);
    stream->LoadValue(&self->values[4]);
}
#endif

}
