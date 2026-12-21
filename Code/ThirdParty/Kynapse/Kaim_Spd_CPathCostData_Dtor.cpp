extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void* lbl_1_data_41E20[];
extern char lbl_1_data_41E10[];
extern void* fn_1_45A748(void*, const char*);

struct PathCostDataVirt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int LoadRaw(void* data);
};
struct PathCostDataObj {
    void* vtbl;
    unsigned int m_4;
    void* m_8;
};
PathCostDataObj* fn_1_420E1C(PathCostDataObj* self, int flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_41E20;
        if (self->m_8 != 0) lbl_1_data_45F60(self->m_8);
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
int fn_1_420EA0(PathCostDataVirt* self, void* node) {
    void* raw = fn_1_45A748(node, lbl_1_data_41E10);
    if (raw == 0) return 0;
    return self->LoadRaw(raw);
}
}
