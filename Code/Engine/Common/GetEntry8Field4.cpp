// Index an array of 8-byte entries at self->entries and return field +4.

extern "C" {
struct Entry8 {
    unsigned int w0;
    void* p4;
};

struct TableObj {
    Entry8* entries;
};

void* GetEntry8Field4(TableObj* self, unsigned int idx)
{
    return self->entries[idx].p4;
}
}
