// Set a bit in a byte field on self and forward the next two arguments.

extern "C" {
void Target(void* a, void* b);

struct Obj {
    unsigned char pad[OFFSET];
    unsigned char flags;
};

void SetBitAndForward(Obj* self, void* a, void* b)
{
    self->flags |= MASK;
    Target(a, b);
}
}
