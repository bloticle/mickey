extern "C" {
extern void (*lbl_1_data_45F60)(void*);
void fn_1_460418(void*, int);
void* fn_1_41B8BC(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}
void fn_1_41B908(void* self) {
    fn_1_460418(self, 0);
}
}
