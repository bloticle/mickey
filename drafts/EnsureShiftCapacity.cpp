// Grow a shifted-capacity buffer if u16_4 * (1 << shift8) < needed.

extern "C" {
struct ShiftBuf {
    unsigned int w0;
    unsigned short count4;
    unsigned short pad6;
    int shift8;
};

void GrowShiftBuf(ShiftBuf* self, int delta);

void EnsureShiftCapacity(ShiftBuf* self, int needed)
{
    int cap = self->count4 * (1 << self->shift8);
    if (cap >= needed)
        return;
    GrowShiftBuf(self, needed - cap);
}
}
