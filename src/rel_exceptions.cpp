extern "C" {
extern unsigned char _eti_init_info[];
void fn_1_70(void** info, register void** base) {
    asm { stw r2, 0(base) }
    *info = _eti_init_info;
}
}
