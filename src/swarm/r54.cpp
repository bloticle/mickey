// Provisional names; retail REL .text 0x43253C..0x43254C.
// Evidence: getter of bss+0x41D8C followed by an empty function.
extern char lbl_1_bss_41D8C[];
extern "C" void* fn_1_43253C() { return lbl_1_bss_41D8C; }
extern "C" void fn_1_432548() {}
