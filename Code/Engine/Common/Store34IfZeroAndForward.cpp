// If flag == 0, store val into self->w34, then forward (self, val, flag).

extern "C" {
struct ObjWith34 {
    unsigned char pad00[0x34];
    unsigned int w34;
};

void ForwardTarget(ObjWith34* self, unsigned int val, int flag);

void Store34IfZeroAndForward(ObjWith34* self, unsigned int val, int flag)
{
    if (flag == 0) {
        self->w34 = val;
    }
    ForwardTarget(self, val, flag);
}
}
