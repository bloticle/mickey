// Forward (b, static_cast<Sub8*>(a)) to target, preserving null.

struct Pad8 {
    unsigned char pad[8];
};

struct Sub8 {
    unsigned int val;
};

struct Derived8 : Pad8, Sub8 {
};

extern "C" {
void ForwardTarget(void* b, Sub8* aAdj);

void SwapWithPlus8OptForward(Derived8* a, void* b)
{
    ForwardTarget(b, a);
}
}
