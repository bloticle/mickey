// Return multiple-inheritance Sub40* (offset +0x40) from Derived*, preserving null.

struct Pad40 {
    unsigned char pad[0x40];
};

struct Sub40 {
    unsigned int val;
};

struct Derived40 : Pad40, Sub40 {
};

extern "C" Sub40* AdjustPlus40IfNonNull(Derived40* p)
{
    return p;
}
