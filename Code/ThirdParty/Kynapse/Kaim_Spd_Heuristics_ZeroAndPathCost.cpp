extern "C" {
extern const float lbl_1_rodata_29288;
extern unsigned char lbl_1_bss_39F6C[];
extern unsigned char lbl_1_bss_39F94[];
struct PathCostHeuristicObj { void* vtbl; unsigned int m_4; void* m_8; };
void* fn_1_41DADC(void) { return lbl_1_bss_39F6C; }
int fn_1_41DAE8(void* self, int a2, void* a, void* b, float* out) { *out = lbl_1_rodata_29288; return 1; }
void fn_1_41DAFC(PathCostHeuristicObj* self, unsigned int v) { self->m_4 = v; }
void* fn_1_41DB04(void) { return lbl_1_bss_39F94; }
int fn_1_41DB10(void* self, int a2, void* a, void* b, float* out) { *out = lbl_1_rodata_29288; return 1; }
}
