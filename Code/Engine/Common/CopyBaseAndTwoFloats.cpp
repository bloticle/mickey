// Call CopyBase(self, other) and copy two floats at +0x38 and +0x3C.

extern "C" {
struct FloatPairObj {
    unsigned char pad00[0x38];
    float f38;
    float f3C;
};

void CopyBase(FloatPairObj* self, FloatPairObj* other);

void CopyBaseAndTwoFloats(FloatPairObj* self, FloatPairObj* other)
{
    CopyBase(self, other);
    other->f38 = self->f38;
    other->f3C = self->f3C;
}
}
