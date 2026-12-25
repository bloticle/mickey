// Placement-fill `count` 12-byte slots with GlobalVal when slot pointer is non-null.

extern "C" {
extern unsigned int GlobalVal;

struct Vec3U32 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
};

void FillVec3WithGlobal(void* /*self*/, Vec3U32* cur, int count)
{
    unsigned int v = GlobalVal;
    for (int i = 0; i < count; ++i) {
        if (cur != 0) {
            cur->x = v;
            cur->y = v;
            cur->z = v;
        }
        cur++;
    }
}
}
