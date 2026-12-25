// Upcast arg1 by +8 (multiple inheritance) and tail-call Target(base, arg2).

extern "C" {
struct Pad8 { unsigned char p[8]; };
struct Base8 { unsigned int b; };
struct Derived8 : Pad8, Base8 {};

void Target(Base8* base, void* arg2);

void ForwardUpcast8(void* /*self*/, Derived8* obj, void* arg2)
{
    Target(static_cast<Base8*>(obj), arg2);
}
}
