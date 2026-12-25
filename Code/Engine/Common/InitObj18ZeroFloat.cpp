// Zero self->w14 and set self->f4 = GlobalFloat.

extern "C" {
extern const float GlobalFloat;

struct Obj18F {
    unsigned int w0;
    float f4;
    unsigned char pad08[0x0C];
    unsigned int w14;
};

void InitObj18ZeroFloat(Obj18F* self)
{
    self->w14 = 0;
    self->f4 = GlobalFloat;
}
}
