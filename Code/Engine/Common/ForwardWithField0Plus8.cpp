// Forward (a, b->p0 + 8) to target.

extern "C" {
struct ObjWith0 {
    char* p0;
};

void ForwardTarget(void* a, void* b);

void ForwardWithField0Plus8(void* a, ObjWith0* b)
{
    ForwardTarget(a, b->p0 + 8);
}
}
