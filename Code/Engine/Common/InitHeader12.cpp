// Zero header words (0, 4), zero u16 at 8, and set u16 at 0xA to val.

extern "C" {
struct InitObj12 {
    unsigned int w0;
    unsigned int w4;
    unsigned short h8;
    unsigned short hA;
};

void InitHeader12(InitObj12* self, unsigned short val)
{
    self->w0 = 0;
    self->w4 = 0;
    self->h8 = 0;
    self->hA = val;
}
}
