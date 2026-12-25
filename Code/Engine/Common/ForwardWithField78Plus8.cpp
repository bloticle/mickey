// Forward (a, b->p78 + 8) to target.

extern "C" {
struct ObjWith78 {
    unsigned char pad00[0x78];
    char* p78;
};

void ForwardTarget(void* a, void* b);

void ForwardWithField78Plus8(void* a, ObjWith78* b)
{
    ForwardTarget(a, b->p78 + 8);
}
}
