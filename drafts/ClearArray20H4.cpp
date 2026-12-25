// Iterate `count` 0x20-byte entries calling Process(&tag, entry), then zero count.

extern "C" {
struct Array20H4 {
    char* data;
    short count;
};

void ProcessEntry(unsigned char* tag, char* entry);

void ClearArray20H4(Array20H4* self)
{
    unsigned char tag = 0;
    short count = self->count;
    char* cur = self->data;
    for (int i = 0; i < count; ++i) {
        ProcessEntry(&tag, cur);
        cur += 0x20;
    }
    self->count = 0;
}
}
