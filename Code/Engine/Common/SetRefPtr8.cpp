// Smart-pointer setter on field +8: IncRef(newPtr), DecRef(oldPtr), store newPtr.

extern "C" {
void IncRef(void* p);
void DecRef(void* p);

struct OwnerP8 {
    unsigned int pad00[2];
    void* p8;
};

void SetRefPtr8(OwnerP8* self, void* newPtr)
{
    if (newPtr != 0) {
        IncRef(newPtr);
    }
    if (self->p8 != 0) {
        DecRef(self->p8);
    }
    self->p8 = newPtr;
}
}
