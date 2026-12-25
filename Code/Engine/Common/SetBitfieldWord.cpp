// Store a 24-bit shifted bitfield into a word member, preserving the low 8 bits.

extern "C" {
struct FieldObj {
    unsigned char pad[OFFSET];
    unsigned int high : 24;
    unsigned int low : 8;
};

void SetBitfieldWord(FieldObj* obj, unsigned int value)
{
    obj->high = value;
}
}
