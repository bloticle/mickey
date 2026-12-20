// Provisional record-array accessors inferred solely from EM1 retail
// .text 0x3D0A08..0x3D0A34, auto_00_003A9014_text.s.
struct Record42 { char bytes[32]; };
struct Array42 { char unknown[0x54]; Record42* records; unsigned short count; };
extern "C" Record42* fn_1_3D0A08(Array42* self, int index) {
    if (index >= self->count) return 0;
    return self->records + (unsigned short)index;
}
extern "C" unsigned short fn_1_3D0A2C(Array42* self) { return self->count; }
