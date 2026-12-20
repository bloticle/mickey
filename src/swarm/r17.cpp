// Provisional identities; retail EM1 REL .text 0x30A61C..0x30A644.
// Evidence: auto_00_002D2F9C_text.s; byte fields inferred from stb/lbz.
struct ProvisionalState17 { unsigned char unknown[0x212]; unsigned char field212; unsigned char field213; };
extern "C" {
int fn_1_30A61C() { return 0; }
void fn_1_30A624(ProvisionalState17* self, unsigned char value) { self->field212 = value; }
void fn_1_30A62C(ProvisionalState17* self, unsigned char value) { self->field213 = value; }
unsigned char fn_1_30A634(ProvisionalState17* self) { return self->field213; }
void fn_1_30A63C() {}
void fn_1_30A640() {}
}
