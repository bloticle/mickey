#pragma once

// One distinct virtual overload per unresolved Wii dispatch slot. The tag
// prevents overrides. It conveys no information about the original signature.
struct EmptyInterface {};
template<unsigned Offset> struct UnknownSlot;
template<unsigned Start, unsigned End, class Base = EmptyInterface>
struct Unresolved : Unresolved<Start, End - 4, Base> {
    virtual void Unknown(UnknownSlot<End - 4>*) = 0;
};
template<unsigned Start, class Base>
struct Unresolved<Start, Start, Base> : Base {};
