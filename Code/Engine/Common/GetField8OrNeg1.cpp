// Return obj->field8 if obj is non-null, otherwise -1.

extern "C" {
struct Node8 {
    unsigned int pad00[2];
    int field8;
};

int GetField8OrNeg1(void* /*a*/, void* /*b*/, const Node8* obj)
{
    if (obj != 0)
        return obj->field8;
    return -1;
}
}
