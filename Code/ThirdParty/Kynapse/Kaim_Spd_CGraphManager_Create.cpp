extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
extern signed char lbl_1_bss_11E2;
struct KaimAllocator {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4();
    virtual void* Alloc(int size, void** out);
};
struct KaimClassRegistry {
    void* list[0xF00];
    int count;
    void PushBack(void* p) { list[count++] = p; }
};
extern KaimClassRegistry lbl_1_bss_11E4;
static inline KaimClassRegistry& GetClassRegistry() {
    if (!lbl_1_bss_11E2) { lbl_1_bss_11E4.count = 0; lbl_1_bss_11E2 = 1; }
    return lbl_1_bss_11E4;
}
struct KaimClassMeta {
    void* m_ptr0; void* m_meta;
    void SetMeta(void* meta) { if (m_meta == 0) { m_meta = meta; GetClassRegistry().PushBack(this); } }
};
extern void* lbl_1_data_41A70[];
extern void* lbl_1_data_41B30[];
extern unsigned char lbl_1_bss_41934[];
extern void fn_1_41E510(void*, int);
extern void fn_1_1C3154(void*);
extern void fn_8000D664(void*, void (*)(void*, int), void (*)(void*), int);
void* fn_1_41E2B8(void* self);
void* fn_1_41E3CC(void* self, int flag);

void* fn_1_41E1D8(void) {
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(0x64, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 0x64, res);
    void* r = obj ? fn_1_41E2B8(obj) : obj;
    ((KaimClassMeta*)lbl_1_bss_41934)->SetMeta(*(void**)r);
    return r;
}
struct GraphMgr {
    void* vtbl0;
    void* m_4; void* m_8; void* m_c;
    unsigned int m_10;
    void* vtbl14;
    void* m_18; void* m_1c; void* m_20;
    void* m_24; void* m_28; void* m_2c;
    void* m_30; void* m_34; void* m_38;
    void* m_3c;
};
void* fn_1_41E2B8(void* p) {
    GraphMgr* self = (GraphMgr*)p;
    self->vtbl0 = lbl_1_data_41A70;
    self->vtbl14 = lbl_1_data_41B30;
    self->m_18 = 0; self->m_1c = 0; self->m_20 = 0;
    self->m_4 = 0; self->m_8 = 0; self->m_c = 0;
    self->m_24 = 0; self->m_28 = 0; self->m_2c = 0;
    self->m_30 = 0; self->m_34 = 0; self->m_38 = 0;
    self->m_3c = 0;
    fn_1_41E510(self, 8);
    return self;
}
struct GraphMap { void* vtbl; void* m_4; };
GraphMap* fn_1_41E33C(GraphMap* self, int flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_41B30;
        void* p = self->m_4;
        if (p != 0) { if (p != 0) fn_8000D664(p, (void (*)(void*, int))fn_1_41E3CC, fn_1_1C3154, 0); }
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
void* fn_1_41E3CC(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
void* fn_1_41E418(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
GraphMgr* fn_1_41E464(GraphMgr* self, int flag) {
    if (self != 0) {
        self->vtbl0 = lbl_1_data_41A70;
        fn_1_41E510(self, 0);
        GraphMap* m = (GraphMap*)&self->vtbl14;
        if (m != 0) {
            m->vtbl = lbl_1_data_41B30;
            void* p = m->m_4;
            if (p != 0) { if (p != 0) fn_8000D664(p, (void (*)(void*, int))fn_1_41E3CC, fn_1_1C3154, 0); }
        }
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
}
