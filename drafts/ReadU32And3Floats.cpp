// Read a u32 and three floats from a byte stream cursor and store into obj.

extern "C" {
struct OutObj {
    unsigned char pad00[0x28];
    float f28;
    float f2C;
    float f30;
    unsigned int u34;
};

static inline float ReadFloat(const unsigned char*& cur)
{
    unsigned int raw = *reinterpret_cast<const unsigned int*>(cur);
    cur += 4;
    return *reinterpret_cast<float*>(&raw);
}

int ReadU32And3Floats(OutObj* obj, const unsigned char** curPtr)
{
    const unsigned char*& cur = *curPtr;
    unsigned int u = *reinterpret_cast<const unsigned int*>(cur);
    cur += 4;
    float a = ReadFloat(cur);
    float b = ReadFloat(cur);
    float c = ReadFloat(cur);
    obj->f28 = a;
    obj->f2C = b;
    obj->f30 = c;
    obj->u34 = u;
    return 1;
}
}
