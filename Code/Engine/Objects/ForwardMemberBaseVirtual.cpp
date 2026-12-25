// Forward a virtual call through a non-zero-offset vtable pointer on a member object.
// Matches retail 20-byte thunks emitting `lwz r3, A(r3); lwz r12, B(r3); lwz r12, V(r12); mtctr r12; bctr`.

struct PadBase {
    unsigned char pad[VT_OFFSET];
};

struct VirtualWithOffset : PadBase {
    virtual void Slot2() = 0;  virtual void Slot3() = 0;  virtual void Slot4() = 0;  virtual void Slot5() = 0;
    virtual void Slot6() = 0;  virtual void Slot7() = 0;  virtual void Slot8() = 0;  virtual void Slot9() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0; virtual void Slot21() = 0;
    virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot40() = 0; virtual void Slot41() = 0;
    virtual void Slot42() = 0; virtual void Slot43() = 0; virtual void Slot44() = 0; virtual void Slot45() = 0;
    virtual void Slot46() = 0; virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0;
    virtual void Slot50() = 0; virtual void Slot51() = 0; virtual void Slot52() = 0; virtual void Slot53() = 0;
    virtual void Slot54() = 0; virtual void Slot55() = 0; virtual void Slot56() = 0; virtual void Slot57() = 0;
    virtual void Slot58() = 0; virtual void Slot59() = 0; virtual void Slot60() = 0; virtual void Slot61() = 0;
    virtual void Slot62() = 0; virtual void Slot63() = 0;
};

#define VCALL_CAT(a, b) a##b
#define VCALL_SLOT(obj, idx) (obj)->VCALL_CAT(Slot, idx)()

extern "C" void ForwardMemberBaseVirtual(char* self)
{
    VirtualWithOffset* member = *reinterpret_cast<VirtualWithOffset**>(self + MEMBER_OFFSET);
    VCALL_SLOT(member, VTABLE_INDEX);
}
