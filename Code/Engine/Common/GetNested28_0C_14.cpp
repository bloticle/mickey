// Return self->p28->pC->p14.

extern "C" {
struct Level2 {
    unsigned char pad00[0x14];
    void* p14;
};

struct Level1 {
    unsigned char pad00[0x0C];
    Level2* p0C;
};

struct Level0 {
    unsigned char pad00[0x28];
    Level1* p28;
};

void* GetNested28_0C_14(const Level0* self)
{
    return self->p28->p0C->p14;
}
}
