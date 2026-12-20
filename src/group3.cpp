// Nullable record accessors. Field names are provisional.
namespace {
struct Record {
    unsigned char unknown[8];
    unsigned field08, field0C, field10;
    unsigned char field14;
};

struct Owner {
    unsigned char unknown[0x10];
    const Record* record;
};
}

extern "C" {
unsigned fn_803D570C(const Owner*) { return 1; }
unsigned fn_803D5714(const Owner*) { return 1; }

unsigned fn_803D571C(const Owner* self) {
    if (self->record)
        return self->record->field08;
    return 0;
}

unsigned fn_803D5738(const Owner* self) {
    if (self->record)
        return self->record->field10;
    return 0;
}

unsigned fn_803D5754(const Owner*) { return 5; }

unsigned fn_803D575C(const Owner* self) {
    if (self->record)
        return self->record->field0C;
    return 0;
}

unsigned fn_803D5778(const Owner* self) {
    if (self->record)
        return self->record->field14;
    return 0;
}
}
