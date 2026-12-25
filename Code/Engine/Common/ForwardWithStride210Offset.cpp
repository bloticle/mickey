// Forward (self + self->idx420 * 0x210) to target.

extern "C" {
struct Stride210Obj {
    unsigned char pad00[0x420];
    int idx420;
};

void ForwardTarget(void* ptr);

void ForwardWithStride210Offset(Stride210Obj* self)
{
    ForwardTarget(reinterpret_cast<char*>(self) + self->idx420 * 0x210);
}
}
