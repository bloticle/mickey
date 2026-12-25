// Free two optional pointer fields at offsets 0 and 4.

extern "C" {
void FreePtr(void* ptr);

struct PairPtr {
    void* p0;
    void* p4;
};

void FreePairIfNonNull(PairPtr* self)
{
    if (self->p0 != 0)
        FreePtr(self->p0);
    if (self->p4 != 0)
        FreePtr(self->p4);
}
}
