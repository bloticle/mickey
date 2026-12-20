// Provisional identities, inferred solely from retail REL .text 0x2A00B8..0x2A00D0.
// First stores a relocated table pointer; second forwards its second argument.
extern int lbl_1_data_16894[];
extern "C" void fn_805005C4(void*);
extern "C" void fn_1_2A00B8(void** object) { *object = lbl_1_data_16894; }
extern "C" void fn_1_2A00C8(void*, void* value) { fn_805005C4(value); }
