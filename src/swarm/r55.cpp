// Retail REL .text 0x43EE7C..0x43EE94. Provisional names/layout inferred
// from lis/addi, stores at offsets 0 and 4, and return. Symbol identity unresolved.
extern unsigned char provisional_table[];
struct ProvisionalPair { void* table; unsigned value; };
extern "C" void fn_1_43EE7C(ProvisionalPair* self) {
    self->table = provisional_table;
    self->value = 0;
}
