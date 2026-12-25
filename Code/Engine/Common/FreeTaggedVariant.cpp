// Release a tagged variant payload (tag 8: pair at +4, tag 6: optional ptr at +4, tag 9: ptr at +4).

extern "C" {
void FreePair(void* pair);
void FreeObj(void* obj);

struct TaggedVar {
    unsigned char tag;
    unsigned char pad01[3];
    void* ptr;
};

void FreeTaggedVariant(TaggedVar* self)
{
    if (self->tag == 8) {
        FreePair(&self->ptr);
    } else if (self->tag == 6 && self->ptr != 0) {
        FreeObj(self->ptr);
    } else if (self->tag == 9) {
        FreeObj(self->ptr);
    }
}
}
