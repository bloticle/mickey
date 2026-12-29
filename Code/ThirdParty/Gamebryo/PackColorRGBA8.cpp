// Gamebryo NiWiiMesh vertex color packer: float[4] -> packed 32-bit color (884 B).
struct Color4f {
    float c[4];
};

extern "C" {
extern const float kScale255;

bool Entry(const Color4f* src, unsigned int count, unsigned int* dst, unsigned int* outFmt) {
    *outFmt = OUT_FMT;
    for (unsigned int i = 0; i < count; ++i) {
        dst[i] = ((unsigned int)(kScale255 * src[i].c[IDX_HI24]) << 24)
               | ((unsigned int)(kScale255 * src[i].c[IDX_HI16]) << 16)
               | ((unsigned int)(kScale255 * src[i].c[IDX_LO8]) << 8)
               | ((unsigned int)(kScale255 * src[i].c[IDX_LO0]));
    }
    return true;
}
}
