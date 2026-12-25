// Forward (a, b) if bit 0x20 of byte b+0xB is set.

extern "C" {
struct FlagsObj0B {
    unsigned char pad00[0xB];
    unsigned char flags0B;
};

void ForwardTarget(void* a, FlagsObj0B* b);

void CallIfFlag0B20(void* a, FlagsObj0B* b)
{
    if (b->flags0B & 0x20) {
        ForwardTarget(a, b);
    }
}
}
