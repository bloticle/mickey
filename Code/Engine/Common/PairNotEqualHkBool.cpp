// Return (self->w0 != self->wC) as a Havok hkBool (bit 24 set when true).

extern "C" {
struct PairEnds {
    unsigned int w0;
    unsigned int pad04[2];
    unsigned int wC;
};

unsigned int PairNotEqualHkBool(const PairEnds* self)
{
    return static_cast<unsigned int>(self->wC != self->w0) << 24;
}
}
