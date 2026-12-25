// Clear self->wD0 and forward (self, a, b, c, (signed char)flag).

extern "C" {
struct ObjD0 {
    unsigned char pad00[0xD0];
    unsigned int wD0;
};

void ForwardTarget(ObjD0* self, void* a, void* b, void* c, signed char flag);

void ClearD0AndForward5(ObjD0* self, void* a, void* b, void* c, signed char flag)
{
    self->wD0 = 0;
    ForwardTarget(self, a, b, c, flag);
}
}
