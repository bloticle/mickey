// Nullable record accessors. Field names are provisional.
namespace {
struct Record {
    unsigned char unknown[8];
    unsigned field08, field0C, field10;
    unsigned char field14;
};

struct Owner {
    unsigned char unknown[0x24];
    const Record* record;
};
}

extern "C" {
unsigned fn_803E91A8(const Owner*) { return 1; }

unsigned fn_803E91B0(const Owner* self) {
    if (self->record)
        return self->record->field08;
    return 0;
}

unsigned fn_803E91CC(const Owner* self) {
    if (self->record)
        return self->record->field10;
    return 0;
}

unsigned fn_803E91E8(const Owner*) { return 0; }

unsigned fn_803E91F0(const Owner* self) {
    if (self->record)
        return self->record->field0C;
    return 0;
}

unsigned fn_803E920C(const Owner* self) {
    if (self->record)
        return self->record->field14;
    return 0;
}
}
