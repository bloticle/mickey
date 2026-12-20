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
unsigned fn_803EA514(const Owner*) { return 1; }
unsigned fn_803EA51C(const Owner*) { return 1; }

unsigned fn_803EA524(const Owner* self) {
    if (self->record)
        return self->record->field08;
    return 0;
}

unsigned fn_803EA540(const Owner* self) {
    if (self->record)
        return self->record->field10;
    return 0;
}

unsigned fn_803EA55C(const Owner*) { return 0; }

unsigned fn_803EA564(const Owner* self) {
    if (self->record)
        return self->record->field0C;
    return 0;
}

unsigned fn_803EA580(const Owner* self) {
    if (self->record)
        return self->record->field14;
    return 0;
}
}
