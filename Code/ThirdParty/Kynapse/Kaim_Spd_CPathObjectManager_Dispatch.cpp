extern "C" {
extern unsigned char lbl_1_bss_41BBC[];
struct MetaChain { unsigned char pad[0x14]; MetaChain* next; };
struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual MetaChain* GetMeta();
};
struct Listener {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void OnRemove(Obj*);
};
struct PathObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void OnEvent40(void*);
    virtual void v15(); virtual void v16(); virtual void v17();
    virtual void OnEvent50(void*);
};
struct List { unsigned int m_0; PathObj** m_items; unsigned int m_count; };
static inline int IsKindOf(MetaChain* m, void* target) {
    for (;;) {
        if (target == (void*)m) return 1;
        m = m->next;
        if (m == 0) return 0;
    }
}
void fn_1_422090(Obj* obj, Listener* listener) {
    if (IsKindOf(obj->GetMeta(), lbl_1_bss_41BBC)) {
        listener->OnRemove(obj);
    }
}
int fn_1_42211C(List* self, void* arg) {
    for (unsigned int i = 0; i < self->m_count; i++) {
        PathObj* p = self->m_items[i];
        if (p != 0) p->OnEvent50(arg);
    }
    return 1;
}
int fn_1_4221A8(List* self, void* arg) {
    for (unsigned int i = 0; i < self->m_count; i++) {
        PathObj* p = self->m_items[i];
        if (p != 0) p->OnEvent40(arg);
    }
    return 1;
}
}
