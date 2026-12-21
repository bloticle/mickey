extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void* lbl_1_data_41A08[];
void fn_1_41E8F0(void** self) { *self = lbl_1_data_41A08; }
void* fn_1_41E900(void* self, int flag) {
    if (self != 0 && flag > 0) lbl_1_data_45F60(self);
    return self;
}
}
