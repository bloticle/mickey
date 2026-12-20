// Only index zero is supported. Names and field types are provisional.
namespace {
struct SingleEntry {
    unsigned char unknown[0x34];
    unsigned value;
};
}

extern "C" {
unsigned fn_803BDCCC(const SingleEntry*) { return 1; }

unsigned fn_803BDCD4(const SingleEntry*, unsigned index) {
    return index == 0 ? 4 : 0;
}

unsigned fn_803BDCE8(const SingleEntry*, unsigned index) {
    return index == 0 ? 3 : 0;
}

unsigned fn_803BDCFC(const SingleEntry* self, unsigned index) {
    if (index == 0)
        return self->value;
    return 0xFFFF;
}
}
