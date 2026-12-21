extern "C" {
extern void (*lbl_1_data_45F60)(void*);
void* fn_1_41E140(void* self, int flag);
void* fn_1_41E18C(void* self, int flag);
void* fn_1_41E078(void* self, int flag) { if (self != 0) { fn_1_41E18C(self, 0); if (flag > 0) lbl_1_data_45F60(self); } return self; }
void* fn_1_41E0DC(void* self, int flag) { if (self != 0) { fn_1_41E140(self, 0); if (flag > 0) lbl_1_data_45F60(self); } return self; }
void* fn_1_41E140(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
void* fn_1_41E18C(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
}
