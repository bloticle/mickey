// Initialize a Havok object's base vptr, optional version halfword at +0x11E, and derived vptr.

extern "C" {
extern void* BaseVtbl;
extern void* DerivedVtbl;
extern int GlobalVersion;

struct HkObj {
    void* vptr;
    unsigned char pad04[0x11A];
    short version;
};

void HkInitVtbl(HkObj* self, int flag)
{
    if (self == 0)
        return;
    self->vptr = &BaseVtbl;
    if (flag != 0) {
        self->version = static_cast<short>(GlobalVersion >> 16);
    }
    self->vptr = &DerivedVtbl;
}
}
