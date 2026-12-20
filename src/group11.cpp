// Only index zero is supported. Names and field types are provisional.
namespace {
struct SingleEntry {
    unsigned char unknown[0x20];
    unsigned value;
};
}

extern "C" {

unsigned fn_803C5F88(const SingleEntry*, unsigned index) {
    return index == 0 ? 1 : 0;
}

unsigned fn_803C5F94(const SingleEntry*, unsigned index) {
    return index == 0 ? 3 : 0;
}

unsigned fn_803C5FA8(const SingleEntry* self, unsigned index) {
    if (index == 0)
        return self->value;
    return 0xFFFF;
}

void fn_803C5FC4(SingleEntry* self, unsigned value, unsigned index) {
    if (index == 0)
        self->value = value;
}
}
