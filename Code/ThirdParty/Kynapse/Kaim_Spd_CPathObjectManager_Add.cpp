extern "C" {
extern void* lbl_1_bss_5A108;
extern unsigned char lbl_1_bss_41934[];
extern void* fn_1_46C7D8(void*, void*);
struct PathObjVirt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void RegisterGraph(void*);
};
struct GraphEntry {
    unsigned char pad[0x84];
    void* m_84;
    unsigned char m_88;
};
struct GraphMgr {
    unsigned int m_0;
    GraphEntry** m_items;
    unsigned int m_count;
};
struct PathObjMgr {
    unsigned int m_0;
    PathObjVirt** m_items;
    unsigned int m_count;
    GraphMgr* m_gm;
    unsigned int m_max;
};
int fn_1_422234(PathObjMgr* self, PathObjVirt* obj) {
    if (self->m_count >= self->m_max) return 0;
    self->m_items[self->m_count] = obj;
    self->m_count++;
    if (self->m_gm == 0) {
        self->m_gm = (GraphMgr*)fn_1_46C7D8(lbl_1_bss_5A108, lbl_1_bss_41934);
        if (self->m_gm == 0) return 0;
        for (unsigned int i = 0; i < self->m_gm->m_count; i++) {
            GraphEntry* e = self->m_gm->m_items[i];
            if (e->m_88) {
                for (unsigned int j = 0; j < self->m_count; j++) {
                    self->m_items[j]->RegisterGraph(e->m_84);
                }
            }
        }
    } else {
        for (unsigned int i = 0; i < self->m_gm->m_count; i++) {
            GraphEntry* e = self->m_gm->m_items[i];
            if (e->m_88) {
                obj->RegisterGraph(e->m_84);
            }
        }
    }
    return 1;
}
}
