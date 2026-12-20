// Only index zero is supported. Names and field types are provisional.
namespace {
struct SingleEntry {
    unsigned char unknown[0x28];
    unsigned value;
};
}

extern "C" {

unsigned fn_803C7B30(const SingleEntry*, unsigned index) {
    return index == 0 ? 3 : 0;
}

unsigned fn_803C7B44(const SingleEntry*, unsigned index) {
    return index == 0 ? 3 : 0;
}

unsigned fn_803C7B58(const SingleEntry* self, unsigned index) {
    if (index == 0)
        return self->value;
    return 0xFFFF;
}

void fn_803C7B74(SingleEntry* self, unsigned value, unsigned index) {
    if (index == 0)
        self->value = value;
}
}
