// Forward (self, 0, self->p0, arg) to Target.

extern "C" {
struct ObjP0 {
    void* p0;
};

void ForwardTarget(ObjP0* self, void* zero, void* p0, void* arg);

void ForwardWithZeroAndField0(ObjP0* self, void* arg)
{
    ForwardTarget(self, 0, self->p0, arg);
}
}
