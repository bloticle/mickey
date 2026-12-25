// Call InitTarget(self->p8), then invoke virtual slot +0x0C (vptr at +4) with 0x106.

struct Pad4V0C {
    unsigned int pad00;
};

struct ObjWithP8Vptr4 : Pad4V0C {
    virtual void Slot08();
    virtual void Slot0C(int code);
    void* p8;
};

extern "C" {
void InitTarget(void* p8);

void InitAndNotify106(ObjWithP8Vptr4* self)
{
    InitTarget(self->p8);
    self->Slot0C(0x106);
}
}
