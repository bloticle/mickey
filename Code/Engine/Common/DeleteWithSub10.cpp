// Deleting destructor: if self != 0, Dtor10(self+0x10, 0), and if flags > 0 Free(self).

extern "C" {
void Dtor10(void* sub, int flag);
void FreeMem(void* self);

char* DeleteWithSub10(char* self, int flags)
{
    if (self != 0) {
        char* sub = self + 0x10;
        if (sub != 0) {
            Dtor10(sub, 0);
        }
        if (flags > 0) {
            FreeMem(self);
        }
    }
    return self;
}
}
