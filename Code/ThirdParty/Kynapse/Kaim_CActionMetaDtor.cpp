extern "C" {
extern void (*lbl_1_data_45F60)(void*);
void* fn_1_41663C(void* self, int flag);

void* fn_1_4165D8(void* self, int flag) {
    if (self != 0) {
        fn_1_41663C(self, 0);
        if (flag > 0) {
            lbl_1_data_45F60(self);
        }
    }
    return self;
}

void* fn_1_41663C(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}
}
