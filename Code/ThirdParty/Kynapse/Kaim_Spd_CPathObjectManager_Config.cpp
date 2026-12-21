extern "C" {
extern const char* fn_1_45B780(void*);
extern const char* fn_1_45B778(void*);
extern int fn_80024A50(const char*, const char*);
extern int fn_8001C084(const char*);
extern char lbl_1_data_41EF8[];
extern char lbl_1_data_41F0C[];
struct PathObjMgrCfg {
    unsigned char pad[0x10];
    int m_max;
    unsigned char pad2[0x8];
    int m_cbSize;
};
int fn_1_421F00(PathObjMgrCfg* self, void* arg) {
    if (arg == 0) return 0;
    if (fn_80024A50(fn_1_45B780(arg), lbl_1_data_41EF8) == 0) {
        const char* v = fn_1_45B778(arg);
        if (v != 0) { self->m_max = fn_8001C084(v); return 1; }
        return 0;
    }
    if (fn_80024A50(fn_1_45B780(arg), lbl_1_data_41F0C) == 0) {
        const char* v = fn_1_45B778(arg);
        if (v != 0) { self->m_cbSize = fn_8001C084(v); return 1; }
        return 0;
    }
    if (arg != 0 && fn_1_45B780(arg) != 0 && fn_1_45B780(arg)[0] == '_') return 1;
    return 0;
}
}
