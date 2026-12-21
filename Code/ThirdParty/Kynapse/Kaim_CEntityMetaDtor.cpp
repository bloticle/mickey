extern "C" {
extern void (*lbl_1_data_45F60)(void*);
void* fn_1_417564(void* self, int flag);

void* fn_1_417500(void* self, int flag) {
    if (self != 0) {
        fn_1_417564(self, 0);
        if (flag > 0) {
            lbl_1_data_45F60(self);
        }
    }
    return self;
}

void* fn_1_417564(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}
}
