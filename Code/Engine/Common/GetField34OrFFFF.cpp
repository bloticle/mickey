// Return self->w34 if flag == 0, else 0xFFFF.

extern "C" {
struct ObjWith34 {
    unsigned char pad00[0x34];
    unsigned int w34;
};

unsigned int GetField34OrFFFF(ObjWith34* self, int flag)
{
    if (flag == 0) {
        return self->w34;
    }
    return 0xFFFFu;
}
}
