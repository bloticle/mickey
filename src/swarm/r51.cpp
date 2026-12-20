// Provisional names; EM1 retail .text 0x4182A4..0x4182B8.
// Evidence: auto_00_004180EC_text.s; clear word at +4, return constant 8.
struct ProvisionalState { unsigned unknown; unsigned value; };
extern "C" void fn_1_4182A4(ProvisionalState* state) { state->value = 0; }
extern "C" unsigned fn_1_4182B0() { return 8; }
