// Provisional identities; EM1 retail .text 0x448D7C..0x448DA4.
// Provenance: auto_00_00440724_text.s; field roles remain unknown.
extern char lbl_1_data_44020[];
struct R57Object { void* table; unsigned unknown; unsigned a,b; unsigned char flag; };
extern "C" int fn_1_448D7C() { return 1; }
extern "C" R57Object* fn_1_448D84(R57Object* self) {
 self->table = lbl_1_data_44020;
 self->a = 0; self->b = 0; self->flag = 0;
 return self;
}
