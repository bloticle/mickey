extern "C" {
struct Vec3 {
    float x, y, z;
};
struct Entity {
    unsigned char pad0[0x34];
    Vec3 pos;
    unsigned char pad1[0xC];
    Vec3 dir;
};
struct VecAttr {
    void* vtbl;
    Vec3 v;
};
struct FloatAttr {
    void* vtbl;
    unsigned int pad;
    float v;
};
void* fn_1_45F850(Entity* e, void* cls, int flag);
int fn_1_463A48(void* self, const Vec3* pos, const Vec3* dir, float angle, float dist);
extern const float lbl_1_rodata_291F0;
extern const float lbl_1_rodata_291F4;
extern unsigned char lbl_1_bss_3618C[];
extern unsigned char lbl_1_bss_36044[];
extern unsigned char lbl_1_bss_3606C[];

int fn_1_4171B0(void* self, Entity* e) {
    if (e == 0) {
        return 0;
    }
    float angle = lbl_1_rodata_291F0;
    FloatAttr* va = (FloatAttr*)fn_1_45F850(e, lbl_1_bss_3618C, 1);
    if (va != 0) {
        angle = va->v;
    }
    Vec3 pos;
    Vec3 dir;
    pos = e->pos;
    dir = e->dir;
    VecAttr* eye = (VecAttr*)fn_1_45F850(e, lbl_1_bss_36044, 1);
    if (eye != 0) {
        pos = eye->v;
    }
    VecAttr* head = (VecAttr*)fn_1_45F850(e, lbl_1_bss_3606C, 1);
    if (head != 0) {
        dir = head->v;
    }
    return fn_1_463A48(self, &pos, &dir, angle, lbl_1_rodata_291F4);
}
}
