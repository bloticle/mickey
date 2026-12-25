// Clear self->p8; if non-null (dead branch on null), atomically increment p->count4.

extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);

struct RefCounted {
    unsigned int pad00;
    int count4;
};

struct RefOwner {
    unsigned int pad00[2];
    RefCounted* p8;
};

void ClearRefOwner8(RefOwner* self)
{
    RefCounted* p = 0;
    self->p8 = 0;
    if (p != 0) {
        int enabled = OSDisableInterrupts();
        p->count4 += 1;
        OSRestoreInterrupts(enabled);
    }
}
}
