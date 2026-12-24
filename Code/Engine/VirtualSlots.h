#pragma once
// Placeholder method tables for classes whose names are unknown. Deriving from VirtualSlots<N>
// leaves N unnamed methods before the first one declared by the derived class.
template <int Index> struct SlotIndex { };

template <int Count> struct VirtualSlots : VirtualSlots<Count - 1> {
    virtual void Unknown(SlotIndex<Count>);
};
template <> struct VirtualSlots<1> {
    virtual void Unknown(SlotIndex<1>);
};

// The same, with one unknown word before the method table pointer.
template <int Count> struct LateVirtualSlots : LateVirtualSlots<Count - 1> {
    virtual void Unknown(SlotIndex<Count>);
};
template <> struct LateVirtualSlots<1> {
    int unknown00;
    virtual void Unknown(SlotIndex<1>);
};
