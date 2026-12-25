// Null-checked pointer offset adjustment: `return self ? self + OFFSET : 0;`.
// Matches retail 16-byte functions emitting `cmpwi r3, 0; beqlr; addi r3, r3, OFF; blr`.

extern "C" char* OffsetIfNonNull(char* self)
{
    return self ? (self + OFFSET_AMT) : 0;
}
