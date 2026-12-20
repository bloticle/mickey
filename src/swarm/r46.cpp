// Provisional pair of field accessors, recovered from EM1 retail REL .text
// 0x3F2E30..0x3F2E44; names and field semantics remain unidentified.
struct Pair_r46 { unsigned first; unsigned second; };
extern "C" void fn_1_3F2E30(Pair_r46* self, unsigned first, unsigned second) {
    self->first = first;
    self->second = second;
}
extern "C" unsigned fn_1_3F2E3C(Pair_r46* self) { return self->first; }
