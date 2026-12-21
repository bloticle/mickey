extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void __register_global_object(void* obj, void* dtor, void* node);
extern void fn_1_465D38(void*, const char*, void*, int, int, int);
extern void fn_1_418AC_dummy();
extern void fn_1_4218AC();
extern void fn_1_420884();
extern char lbl_1_data_42068[];
extern void* lbl_1_data_42228[];
extern unsigned char lbl_1_bss_41BD8[];
extern unsigned char lbl_1_bss_41BE4[];
extern const float lbl_1_rodata_292F8;
extern const float lbl_1_rodata_292FC;

struct PathObjVirt {
    unsigned char pad[0x4C];
    virtual void v0();
};
struct PathObjVirtReal {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void OnRemove();
};
struct ObjVec {
    unsigned int m_0;
    PathObjVirtReal** m_items;
    unsigned int m_count;
};
int fn_1_422398(ObjVec* self, PathObjVirtReal* item) {
    item->OnRemove();
    int found = 0;
    unsigned int i = 0;
    for (; i < self->m_count; i++) {
        if (self->m_items[i] == item) {
            found = 1;
            break;
        }
    }
    if (found) {
        for (; i < self->m_count - 1; i++) {
            self->m_items[i] = self->m_items[i + 1];
        }
        self->m_count--;
        return 1;
    }
    return 0;
}
void* fn_1_422468(void) { return lbl_1_bss_41BE4; }
void fn_1_422474(void) {
    fn_1_465D38(lbl_1_bss_41BE4, lbl_1_data_42068, (void*)fn_1_4218AC, 0, 0, 0);
    __register_global_object(lbl_1_bss_41BE4, (void*)fn_1_420884, lbl_1_bss_41BD8);
}
struct GraphHeader {
    void* vtbl;
    unsigned int m_4;
    float m_8;
    unsigned int m_w[20];
    unsigned char m_5c;
};
void fn_1_4224D8(GraphHeader* self) {
    self->vtbl = lbl_1_data_42228;
    self->m_4 = 0x1F;
    self->m_8 = lbl_1_rodata_292F8;
    self->m_w[0] = 0;
    self->m_w[1] = 0;
    self->m_w[2] = 0;
    self->m_w[3] = 0;
    self->m_w[4] = 0;
    self->m_w[5] = 0;
    self->m_w[6] = 0;
    self->m_w[7] = 0;
    self->m_w[8] = 0;
    self->m_w[9] = 0;
    self->m_w[10] = 0;
    self->m_w[11] = 0;
    self->m_w[12] = 0;
    self->m_w[13] = 0;
    self->m_w[14] = 0;
    self->m_w[15] = 0;
    self->m_w[16] = 0;
    self->m_w[17] = 0;
    self->m_w[18] = 0;
    self->m_w[19] = 0;
    self->m_5c = 0;
}
struct GraphBase {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void Clear();
};
void* fn_1_422554(GraphBase* self, int flag) {
    if (self != 0) {
        *(void***)self = lbl_1_data_42228;
        self->Clear();
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
struct EdgeRef {
    int m_0;
    int m_4;
};
void fn_1_4225C8(EdgeRef* self) {
    self->m_0 = -1;
    self->m_4 = 0;
}
struct VertexRef {
    int m_0;
    float m_4, m_8, m_c;
    int m_10;
};
void fn_1_4225DC(VertexRef* self) {
    self->m_0 = -1;
    float z = lbl_1_rodata_292FC;
    self->m_4 = z;
    self->m_8 = z;
    self->m_c = z;
    self->m_10 = 0;
}
}
