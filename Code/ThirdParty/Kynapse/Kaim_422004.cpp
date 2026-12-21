extern "C" {
extern unsigned char lbl_1_bss_41BBC[];
struct MetaChain {
    unsigned char pad[0x14];
    MetaChain* next;
};
struct Obj422004 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3();
    virtual MetaChain* GetMeta();
};
struct Listener422004 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6();
    virtual void OnEvent(Obj422004*);
};
static inline int IsKindOf(MetaChain* m, void* target) {
    for (;;) {
        if (target == (void*)m) return 1;
        m = m->next;
        if (m == 0) return 0;
    }
}
void fn_1_422004(Obj422004* obj, Listener422004* listener) {
    if (IsKindOf(obj->GetMeta(), lbl_1_bss_41BBC)) {
        listener->OnEvent(obj);
    }
}
}
