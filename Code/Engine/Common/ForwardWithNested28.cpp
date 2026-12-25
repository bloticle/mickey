// Forward (a, b->p0->p28) to target.

extern "C" {
struct Inner28 {
    unsigned char pad00[0x28];
    void* p28;
};

struct Outer0 {
    Inner28* p0;
};

void ForwardTarget(void* a, void* p);

void ForwardWithNested28(void* a, Outer0* b)
{
    ForwardTarget(a, b->p0->p28);
}
}
