// If a != 0 && b != 0, forward (a, a->p8) to Target.

extern "C" {
struct ObjWithP8 {
    unsigned int pad00[2];
    void* p8;
};

void ForwardTarget(ObjWithP8* a, void* p8);

void CallWithField8IfBothNonNull(ObjWithP8* a, void* b)
{
    if (a != 0 && b != 0) {
        ForwardTarget(a, a->p8);
    }
}
}
