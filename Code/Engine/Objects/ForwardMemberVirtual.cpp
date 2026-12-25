// Forward a virtual call on a pointer member: `self->member->VFunc()`.
// Matches retail 20-byte thunks emitting `lwz r3, A(r3); lwz r12, 0(r3); lwz r12, V(r12); mtctr r12; bctr`.

struct VirtualInterface {
    virtual void Slot2() = 0;  // +0x08
    virtual void Slot3() = 0;  // +0x0c
    virtual void Slot4() = 0;  // +0x10
    virtual void Slot5() = 0;  // +0x14
    virtual void Slot6() = 0;  // +0x18
    virtual void Slot7() = 0;  // +0x1c
    virtual void Slot8() = 0;  // +0x20
    virtual void Slot9() = 0;  // +0x24
    virtual void Slot10() = 0; // +0x28
    virtual void Slot11() = 0; // +0x2c
    virtual void Slot12() = 0; // +0x30
    virtual void Slot13() = 0; // +0x34
    virtual void Slot14() = 0; // +0x38
    virtual void Slot15() = 0; // +0x3c
    virtual void Slot16() = 0; // +0x40
    virtual void Slot17() = 0; // +0x44
    virtual void Slot18() = 0; // +0x48
    virtual void Slot19() = 0; // +0x4c
    virtual void Slot20() = 0; // +0x50
    virtual void Slot21() = 0; // +0x54
    virtual void Slot22() = 0; // +0x58
    virtual void Slot23() = 0; // +0x5c
    virtual void Slot24() = 0; // +0x60
    virtual void Slot25() = 0; // +0x64
    virtual void Slot26() = 0; // +0x68
    virtual void Slot27() = 0; // +0x6c
    virtual void Slot28() = 0; // +0x70
    virtual void Slot29() = 0; // +0x74
    virtual void Slot30() = 0; // +0x78
    virtual void Slot31() = 0; // +0x7c
    virtual void Slot32() = 0; // +0x80
    virtual void Slot33() = 0; // +0x84
    virtual void Slot34() = 0; // +0x88
    virtual void Slot35() = 0; // +0x8c
    virtual void Slot36() = 0; // +0x90
    virtual void Slot37() = 0; // +0x94
    virtual void Slot38() = 0; // +0x98
    virtual void Slot39() = 0; // +0x9c
    virtual void Slot40() = 0; // +0xa0
    virtual void Slot41() = 0; // +0xa4
    virtual void Slot42() = 0; // +0xa8
    virtual void Slot43() = 0; // +0xac
    virtual void Slot44() = 0; // +0xb0
    virtual void Slot45() = 0; // +0xb4
    virtual void Slot46() = 0; // +0xb8
    virtual void Slot47() = 0; // +0xbc
    virtual void Slot48() = 0; // +0xc0
    virtual void Slot49() = 0; // +0xc4
    virtual void Slot50() = 0; // +0xc8
    virtual void Slot51() = 0; // +0xcc
    virtual void Slot52() = 0; // +0xd0
    virtual void Slot53() = 0; // +0xd4
    virtual void Slot54() = 0; // +0xd8
    virtual void Slot55() = 0; // +0xdc
    virtual void Slot56() = 0; // +0xe0
    virtual void Slot57() = 0; // +0xe4
    virtual void Slot58() = 0; // +0xe8
    virtual void Slot59() = 0; // +0xec
    virtual void Slot60() = 0; // +0xf0
    virtual void Slot61() = 0; // +0xf4
    virtual void Slot62() = 0; // +0xf8
    virtual void Slot63() = 0; // +0xfc
};

#define VCALL_CAT(a, b) a##b
#define VCALL_SLOT(obj, idx) (obj)->VCALL_CAT(Slot, idx)()

extern "C" void ForwardMemberVirtual(char* self)
{
    VirtualInterface* member = *reinterpret_cast<VirtualInterface**>(self + MEMBER_OFFSET);
    VCALL_SLOT(member, VTABLE_INDEX);
}
