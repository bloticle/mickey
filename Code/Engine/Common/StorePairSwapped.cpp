// Store (arg2, arg1) into (self->w0, self->w4).

extern "C" {
struct PairObj {
    unsigned int w0;
    unsigned int w4;
};

void StorePairSwapped(PairObj* self, unsigned int a, unsigned int b)
{
    self->w0 = b;
    self->w4 = a;
}
}
