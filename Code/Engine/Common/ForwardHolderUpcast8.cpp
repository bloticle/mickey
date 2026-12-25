// Load (*holder)->obj28, upcast by +8, and tail-call Target.

extern "C" {
struct Pad8 { unsigned char p[8]; };
struct Base8 { unsigned int b; };
struct Derived8 : Pad8, Base8 {};

struct Outer {
    unsigned char pad00[0x28];
    Derived8* obj;
};

void Target(Base8* base);

void ForwardHolderUpcast8(void* /*self*/, Outer** holder)
{
    Target(static_cast<Base8*>((*holder)->obj));
}
}
