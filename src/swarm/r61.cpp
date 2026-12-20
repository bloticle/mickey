// Provisional identities; layouts recovered from retail REL .text 0x4688A0-0x4688D0.
struct R61 { char pad[8]; unsigned count; char gap[32]; float value; float *a; float *b; float *values; };
extern "C" void fn_1_4688A0(R61* p, float value) { p->value = value; }
extern "C" void fn_1_4688A8(R61* p, int index, float value) {
    if (index < 0 || (unsigned)index >= p->count) return;
    p->values[index] = value;
}
