// Retail EM1 REL .text 0x2B8010..0x2B806C; provisional address names.
// Function-address accessors evidenced by lis/addi relocations in retail disassembly.
typedef void (*Function)();
extern "C" {
void fn_1_1A2290(); void fn_1_1A7224(); void fn_1_1AA3F4();
void fn_1_1AA560(); void fn_1_1B30C0(); void fn_1_1B3280(); void fn_1_1B0E94();
int fn_1_2B8010() { return 2; }
Function fn_1_2B8018() { return fn_1_1A2290; }
Function fn_1_2B8024() { return fn_1_1A7224; }
Function fn_1_2B8030() { return fn_1_1AA3F4; }
Function fn_1_2B803C() { return fn_1_1AA560; }
Function fn_1_2B8048() { return fn_1_1B30C0; }
Function fn_1_2B8054() { return fn_1_1B3280; }
Function fn_1_2B8060() { return fn_1_1B0E94; }
}
