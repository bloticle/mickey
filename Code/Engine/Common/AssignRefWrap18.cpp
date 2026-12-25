// Handle-wrapper assignment on field +0x18 if new value differs.

extern "C" {
void IncRefWrap(void** p);
void DecRefWrap(void** p);

struct HandleOwner18 {
    unsigned char pad00[0x18];
    void* p18;
};

void AssignRefWrap18(HandleOwner18* self, void* const* pVal)
{
    void* val = *pVal;
    if (self->p18 != val) {
        void* tmp = val;
        IncRefWrap(&tmp);
        DecRefWrap(&self->p18);
        self->p18 = tmp;
    }
}
}
