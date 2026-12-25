// Read one uint32 and three floats from a stream cursor into an object.

extern "C" {
struct OutObj {
    unsigned char pad00[0x28];
    float x;
    float y;
    float z;
    unsigned int tag;
};

struct Stream {
    unsigned int* pos;
    inline void ReadU32(unsigned int* out)
    {
        *out = *pos;
        pos += 1;
    }
    inline unsigned int ReadU32()
    {
        unsigned int v = *pos;
        pos += 1;
        return v;
    }
};

static inline float BitsToFloat(unsigned int bits)
{
    return *reinterpret_cast<float*>(&bits);
}

int ReadTagAndVec3(OutObj* out, Stream* stream)
{
    unsigned int tag = stream->ReadU32();
    unsigned int xRaw, yRaw, zRaw;
    stream->ReadU32(&xRaw);
    stream->ReadU32(&yRaw);
    stream->ReadU32(&zRaw);
    float x = BitsToFloat(xRaw);
    float y = BitsToFloat(yRaw);
    float z = BitsToFloat(zRaw);
    out->x = x;
    out->y = y;
    out->z = z;
    out->tag = tag;
    return 1;
}
}
