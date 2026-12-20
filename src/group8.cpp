// Only index zero is supported. Names and field types are provisional.
namespace {
struct SingleEntry {
    unsigned char unknown[0x2C];
    unsigned value;
};
}

extern "C" {

unsigned fn_803BEE68(const SingleEntry*, unsigned index) {
    return index == 0 ? 4 : 0;
}

unsigned fn_803BEE7C(const SingleEntry*, unsigned index) {
    return index == 0 ? 3 : 0;
}

unsigned fn_803BEE90(const SingleEntry* self, unsigned index) {
    if (index == 0)
        return self->value;
    return 0xFFFF;
}

void fn_803BEEAC(SingleEntry* self, unsigned value, unsigned index) {
    if (index == 0)
        self->value = value;
}
}
