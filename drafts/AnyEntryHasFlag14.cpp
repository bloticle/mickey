// Return 1 if any 8-byte entry in [begin, end) has bit 0x01000000 set in entry->p4->w14.

extern "C" {
struct InnerObj {
    unsigned char pad00[0x14];
    unsigned int flags14;
};

struct Entry8 {
    unsigned int w0;
    InnerObj* p4;
};

struct RangeObj {
    unsigned char pad00[0x88];
    Entry8* begin;
    Entry8* end;
};

int AnyEntryHasFlag14(RangeObj* self)
{
    for (Entry8* it = self->begin; it != self->end; ++it) {
        if ((it->p4->flags14 & 0x01000000u) != 0) {
            return 1;
        }
    }
    return 0;
}
}
