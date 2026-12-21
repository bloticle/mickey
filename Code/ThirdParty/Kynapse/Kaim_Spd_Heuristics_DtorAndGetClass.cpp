extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void* lbl_1_bss_5A108;
extern unsigned char lbl_1_bss_41934[];
extern unsigned char lbl_1_bss_41B94[];
extern void fn_8000D5EC(void*, void (*)(void*, int), int, int);
extern void* fn_1_41B8BC(void*, int);
extern void* fn_1_41F78C(void*, unsigned int, void*);
extern void* fn_1_46C7D8(void*, void*);
extern unsigned char lbl_1_bss_39E54[];
extern unsigned char lbl_1_bss_39E7C[];
extern unsigned char lbl_1_bss_39EA4[];
extern unsigned char lbl_1_bss_39ECC[];
extern unsigned char lbl_1_bss_39EF4[];
extern unsigned char lbl_1_bss_39F1C[];
extern unsigned char lbl_1_bss_39F44[];
struct PathCostHeuristicObj { void* vtbl; unsigned int m_4; void* m_8; };
void fn_1_41D65C(PathCostHeuristicObj* self, unsigned int val) {
    if (self->m_4 != val) {
        self->m_4 = val;
        void* mgr = fn_1_46C7D8(lbl_1_bss_5A108, lbl_1_bss_41934);
        if (mgr != 0) self->m_8 = fn_1_41F78C(mgr, val, lbl_1_bss_41B94);
        else self->m_8 = 0;
    }
}
void* fn_1_41D6DC(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
void* fn_1_41D728(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
void* fn_1_41D774(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
void* fn_1_41D9CC(void* self, int flag);
void* fn_1_41D7C0(void* self, int flag) { if (self != 0) { fn_1_41D9CC(self, 0); if (flag > 0) lbl_1_data_45F60(self); } return self; }
void* fn_1_41D824(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
void* fn_1_41D870(void* self, int flag) { if (self != 0) { fn_8000D5EC((char*)self + 0xF8, (void (*)(void*, int))fn_1_41B8BC, 0x10, 0x14); if (flag > 0) lbl_1_data_45F60(self); } return self; }
void* fn_1_41D8E4(void* self, int flag) { if (self != 0) { fn_8000D5EC((char*)self + 0x8, (void (*)(void*, int))fn_1_41B8BC, 0x10, 0x14); if (flag > 0) lbl_1_data_45F60(self); } return self; }
void* fn_1_41D958(void* self, int flag) { if (self != 0) { fn_8000D5EC((char*)self + 0xF8, (void (*)(void*, int))fn_1_41B8BC, 0x10, 0x14); if (flag > 0) lbl_1_data_45F60(self); } return self; }
void* fn_1_41D9CC(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
void* fn_1_41DA18(void) { return lbl_1_bss_39E7C; }
void* fn_1_41DA24(void) { return lbl_1_bss_39EA4; }
void* fn_1_41DA30(void) { return lbl_1_bss_39ECC; }
void* fn_1_41DA3C(void) { return lbl_1_bss_39EF4; }
void* fn_1_41DA48(void) { return lbl_1_bss_39F1C; }
void* fn_1_41DA54(void) { return lbl_1_bss_39E54; }
void* fn_1_41DA60(void) { return lbl_1_bss_39F44; }
}
