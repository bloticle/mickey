// Provisional initializer; EM1 retail REL .text 0x45038C.
// Field names inferred only from stores; identity remains unresolved.
extern char lbl_1_data_45020[];
struct R58Object { void* table; unsigned preserved; unsigned count; unsigned capacity; };
extern "C" void fn_1_45038C(R58Object* self) {
    self->table = lbl_1_data_45020;
    self->count = 0;
    self->capacity = 0;
}
