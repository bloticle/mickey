// Deleting-destructor wrapper: if self != 0, Dtor(self->p0, 1) and if flags > 0 Free(self).

extern "C" {
struct WrapObj {
    void* p0;
};

void InnerDtor(void* ptr, int flag);
void FreeMem(void* ptr);

WrapObj* DeleteWrapObj(WrapObj* self, int flags)
{
    if (self != 0) {
        InnerDtor(self->p0, 1);
        if (flags > 0) {
            FreeMem(self);
        }
    }
    return self;
}
}
