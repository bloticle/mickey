extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
extern void* lbl_1_bss_5A108;
extern unsigned char lbl_1_bss_41BE4[];
extern void* fn_1_46C7D8(void*, void*);
extern void* fn_1_41F028(void*, const char*);
extern void* fn_1_41F8A0(void*, const char*, void*, unsigned char, unsigned char);
struct KaimAllocator {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4();
    virtual void* Alloc(int size, void** out);
};
struct PathObjMgrVirt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void AddGraph(void*);
};
struct GraphEntry {
    void* vtbl;
    char name[0x80];
    void* m_84;
    unsigned char m_88;
};
struct GraphList {
    unsigned int m_0;
    GraphEntry** m_items;
    unsigned int m_count;
    unsigned int m_cap;
};
int fn_1_41F470(GraphList* self, const char* name, void* graph, unsigned char b88, unsigned char b110) {
    if (name == 0) return 0;
    if (graph == 0) return 0;
    if (fn_1_41F028(self, name) != 0) return 0;
    if (self->m_count == self->m_cap) {
        self->m_cap = self->m_cap == 0 ? 8 : self->m_cap * 2;
        unsigned int sz = self->m_cap * 4;
        void* buf = 0;
        void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc((int)sz, &buf);
        if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(buf, (int)sz, res);
        GraphEntry** nb = (GraphEntry**)buf;
        for (unsigned int i = 0; i < self->m_count; i++) {
            nb[i] = self->m_items[i];
        }
        lbl_1_data_45F60(self->m_items);
        self->m_items = nb;
    }
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(0x114, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 0x114, res);
    GraphEntry* e = obj ? (GraphEntry*)fn_1_41F8A0(obj, name, graph, b88, b110) : (GraphEntry*)obj;
    self->m_items[self->m_count] = e;
    self->m_count++;
    if (self->m_items[self->m_count - 1]->m_88) {
        PathObjMgrVirt* pm = (PathObjMgrVirt*)fn_1_46C7D8(lbl_1_bss_5A108, lbl_1_bss_41BE4);
        if (pm != 0) {
            pm->AddGraph(graph);
        }
    }
    return 1;
}
}
