// Copy self->p14 to self->p28 and self->p14 + 8 to self->p2C.

extern "C" {
struct SpanObj {
    unsigned char pad00[0x14];
    char* p14;
    unsigned char pad18[0x10];
    char* p28;
    char* p2C;
};

void InitSpan28From14(SpanObj* self)
{
    char* p = self->p14;
    self->p28 = p;
    self->p2C = p + 8;
}
}
