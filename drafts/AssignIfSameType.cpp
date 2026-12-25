// If self->GetType() == other->GetType(), copy other->f8 to self->f8 and set self->b4 = 1.

struct TypedBase {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual unsigned int GetType();
};

struct TypedFloatObj : TypedBase {
    unsigned char b4;
    float f8;
};

extern "C" TypedFloatObj* AssignIfSameType(TypedFloatObj* self, TypedFloatObj* other)
{
    unsigned int t = self->GetType();
    if (other->GetType() == t) {
        self->f8 = other->f8;
        self->b4 = 1;
    }
    return self;
}
