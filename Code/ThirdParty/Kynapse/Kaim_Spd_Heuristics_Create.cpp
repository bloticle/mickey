extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
extern signed char lbl_1_bss_11E2;
extern void* lbl_1_data_41128[];
extern void* lbl_1_data_411E0[];
extern void* lbl_1_data_41188[];
extern unsigned char lbl_1_bss_39F44[];
extern unsigned char lbl_1_bss_39F6C[];
extern unsigned char lbl_1_bss_39F94[];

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
struct Obj8 { void* vtbl; unsigned int m_4; };
static inline Obj8* Init_41D26C(void* p) { Obj8* r = (Obj8*)p; if (r != 0) { r->m_4 = 0; r->vtbl = lbl_1_data_411E0; } return r; }
Obj8* fn_1_41D26C(void) {
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(8, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 8, res);
    Obj8* r = Init_41D26C(obj);
    ((KaimClassMeta*)lbl_1_bss_39F44)->SetMeta(r->vtbl);
    return r;
}
void* fn_1_41D35C(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
void* fn_1_41D3A8(void* self, int flag) { if (self != 0 && flag > 0) lbl_1_data_45F60(self); return self; }
static inline Obj8* Init_41D3F4(void* p) { Obj8* r = (Obj8*)p; if (r != 0) { r->m_4 = 0; r->vtbl = lbl_1_data_41188; } return r; }
Obj8* fn_1_41D3F4(void) {
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(8, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 8, res);
    Obj8* r = Init_41D3F4(obj);
    ((KaimClassMeta*)lbl_1_bss_39F6C)->SetMeta(r->vtbl);
    return r;
}
struct PathCostHeuristicObj { void* vtbl; unsigned int m_4; void* m_8; };
static inline PathCostHeuristicObj* Init_41D4E4(void* p) {
    PathCostHeuristicObj* r = (PathCostHeuristicObj*)p;
    if (r != 0) { r->m_4 = 0; r->vtbl = lbl_1_data_41128; r->m_8 = 0; }
    return r;
}
PathCostHeuristicObj* fn_1_41D4E4(void) {
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(0xC, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 0xC, res);
    PathCostHeuristicObj* r = Init_41D4E4(obj);
    ((KaimClassMeta*)lbl_1_bss_39F94)->SetMeta(r->vtbl);
    return r;
}
}
