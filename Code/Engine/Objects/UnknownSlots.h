#pragma once

// Base with Count virtual functions that have not been identified yet, so a derived
// declaration can name only the slot it uses. The dispatch pointer is the first word.
template <int Count> struct UnknownSlots : UnknownSlots<Count - 1> {
    virtual void Unknown(char (*)[Count]);
};
template <> struct UnknownSlots<1> {
    virtual void Unknown(char (*)[1]);
};

// Complete first block, so longer tables do not nest both chains.
struct FirstFiftySlots : UnknownSlots<50> {
};

// Continues a long dispatch table; one chain is limited by the compiler's template depth.
template <int Count, class Base> struct SlotsAfter : SlotsAfter<Count - 1, Base> {
    virtual void Unknown(Base*, char (*)[Count]);
};
template <class Base> struct SlotsAfter<0, Base> : Base {
};
