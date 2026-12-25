// Invoke ActionA(self + 0x80, static_cast<Sub8*>(b->p0->p28)) and ActionB(self, b).

struct Pad8 {
    unsigned char pad[8];
};

struct Sub8 {
    unsigned int val;
};

struct Derived8 : Pad8, Sub8 {
};

struct Inner28 {
    unsigned char pad00[0x28];
    Derived8* p28;
};

struct Outer0 {
    Inner28* p0;
};

extern "C" {
void ActionA(void* sub80, Sub8* p);
void ActionB(void* self, Outer0* b);

void CallTwoWithNested28Sub8(char* self, Outer0* b)
{
    ActionA(self + 0x80, b->p0->p28);
    ActionB(self, b);
}
}
