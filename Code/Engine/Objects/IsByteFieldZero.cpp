// Return true if an unsigned byte field is zero (`return self->field == 0;`).
// Matches retail 16-byte functions emitting `lbz r0, OFF(r3); cntlzw r0, r0; srwi r3, r0, 5; blr`.

extern "C" unsigned int IsByteFieldZero(const char* self)
{
    return *reinterpret_cast<const unsigned char*>(self + FIELD_OFFSET) == 0;
}
