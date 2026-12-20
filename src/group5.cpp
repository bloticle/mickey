// Nullable record accessors. Field names are provisional.
namespace {
struct Record {
    unsigned char unknown[8];
    unsigned field08, field0C, field10;
    unsigned char field14;
};

struct Owner {
    unsigned char unknown[0x1C];
    const Record* record;
};
}

extern "C" {
unsigned fn_803D8CE8(const Owner*) { return 1; }
unsigned fn_803D8CF0(const Owner*) { return 1; }

unsigned fn_803D8CF8(const Owner* self) {
    if (self->record)
        return self->record->field08;
    return 0;
}

unsigned fn_803D8D14(const Owner* self) {
    if (self->record)
        return self->record->field10;
    return 0;
}

unsigned fn_803D8D30(const Owner*) { return 3; }

unsigned fn_803D8D38(const Owner* self) {
    if (self->record)
        return self->record->field0C;
    return 0;
}

unsigned fn_803D8D54(const Owner* self) {
    if (self->record)
        return self->record->field14;
    return 0;
}
}
