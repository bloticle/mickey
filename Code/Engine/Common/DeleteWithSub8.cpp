// Deleting destructor: if self != 0, Dtor8(self+8), DtorBase(self, 0), and if flags > 0 Free(self).

extern "C" {
void Dtor8(void* sub);
void DtorBase(void* self, int flag);
void FreeMem(void* self);

char* DeleteWithSub8(char* self, int flags)
{
    if (self != 0) {
        char* sub = self + 8;
        if (sub != 0) {
            Dtor8(sub);
        }
        DtorBase(self, 0);
        if (flags > 0) {
            FreeMem(self);
        }
    }
    return self;
}
}
