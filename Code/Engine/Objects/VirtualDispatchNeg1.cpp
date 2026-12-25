// Virtual dispatch wrapper that passes -1 as the second argument.
// Matches retail DOL functions that tail-call vtable slot +0x08 with r4 = -1.

struct VirtualObject {
    virtual void Slot8(int value) = 0;
};

extern "C" void DispatchNeg1(VirtualObject* object)
{
    object->Slot8(-1);
}
