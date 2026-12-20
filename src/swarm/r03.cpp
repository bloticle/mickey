// Provisional dispatch names and layout inferred solely from EM1 REL .text 0x2996F8-0x2997D8.
// Global symbol follows retail disassembly; return type remains provisional.
struct Dispatch;
typedef int (*Method)(Dispatch*);
struct Dispatch { Method* table; };
extern Dispatch** lbl_80768140;
extern "C" int fn_1_2996F8() { Dispatch* p = *lbl_80768140; return p->table[15](p); }
extern "C" int fn_1_299714() { Dispatch* p = *lbl_80768140; return p->table[16](p); }
extern "C" int fn_1_299730() { Dispatch* p = *lbl_80768140; return p->table[13](p); }
extern "C" int fn_1_29974C() { Dispatch* p = *lbl_80768140; return p->table[14](p); }
extern "C" int fn_1_299768() { Dispatch* p = *lbl_80768140; return p->table[17](p); }
extern "C" int fn_1_299784() { Dispatch* p = *lbl_80768140; return p->table[18](p); }
extern "C" int fn_1_2997A0() { Dispatch* p = *lbl_80768140; return p->table[19](p); }
extern "C" int fn_1_2997BC() { Dispatch* p = *lbl_80768140; return p->table[20](p); }
