// Provisional getters inferred solely from retail EM1 REL instructions.
// Provenance: .text 0x32F868..0x32F878; field meanings remain unknown.
struct R21Object { char unknown[20]; unsigned short field14; char pad16[6]; unsigned int field1c; };
extern "C" unsigned short fn_1_32F868(const R21Object* p) { return p->field14; }
extern "C" unsigned int fn_1_32F870(const R21Object* p) { return p->field1c; }
