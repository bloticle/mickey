// Read two u32s from a stream cursor into obj->w1C and obj->w20, return 1.

extern "C" {
struct Out1C20 {
    unsigned char pad00[0x1C];
    unsigned int w1C;
    unsigned int w20;
};

static inline unsigned int ReadU32(const unsigned char** curPtr)
{
    unsigned int val = *reinterpret_cast<const unsigned int*>(*curPtr);
    *curPtr += 4;
    return val;
}

int ReadTwoU32To1C20(Out1C20* obj, const unsigned char** curPtr)
{
    obj->w1C = ReadU32(curPtr);
    obj->w20 = ReadU32(curPtr);
    return 1;
}
}
