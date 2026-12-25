// Destroy a tagged union value (tags 6, 8, 9).

extern "C" {
struct TaggedVal {
    unsigned char tag;
    unsigned char pad[3];
    void* ptr;
};

void DtorTag8(void* payload);
void FreePtr(void* ptr);

void DestroyTaggedVal(TaggedVal* self)
{
    unsigned char tag = self->tag;
    if (tag == 8) {
        DtorTag8(&self->ptr);
    } else {
        if (tag == 6) {
            void* p = self->ptr;
            if (p != 0)
                FreePtr(p);
        }
        if (tag == 9) {
            FreePtr(self->ptr);
        }
    }
}
}
