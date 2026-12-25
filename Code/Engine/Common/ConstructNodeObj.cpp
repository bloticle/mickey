// Multiple-inheritance constructor shared by three 244-byte REL classes.

extern "C" {
extern void* BaseVtbl[];
extern void* Sub8Vtbl;
extern void* Sub50Vtbl;
extern void* DerivedVtbl[];
extern const float InitFloat;
extern const unsigned int GlobalVal;

void ElemCtorA(void*);
void ElemDtorA(void*, int);
void ElemCtorB(void*);
void ElemDtorB(void*, int);

void InitMember8(void* arr, int elemSize, int count, void (*ctor)(void*), void (*dtor)(void*, int));
void InitArray30(void* arr, int elemSize, int count, void (*ctor)(void*), void (*dtor)(void*, int));
void InitMember50(void* obj);
void ResizeArray30(void* arr, int size, int zero);

struct Sub8 {
    void* vptr;
    unsigned char pad04[0x1C];
    float f20;
    float f24;

    Sub8()
    {
        InitMember8(this, 8, 12, ElemCtorA, ElemDtorA);
        vptr = &Sub8Vtbl;
        float v = InitFloat;
        f20 = v;
        f24 = v;
    }
};

struct Sub50 {
    void* vptr;
    unsigned char pad04[0x0C];
    unsigned int w10;
    unsigned int w14;

    Sub50()
    {
        InitMember50(this);
        unsigned int val = GlobalVal;
        vptr = &Sub50Vtbl;
        w10 = val;
        w14 = 0;
    }
};

struct Base0 {
    void* vptr0;
};

struct Base4 {
    void* vptr4;
    Sub8 sub8;
    unsigned char arr30[0x20];
    Sub50 sub50;

    Base4()
    {
        InitArray30(arr30, 3, 0, ElemCtorB, ElemDtorB);
        ResizeArray30(arr30, 0x14, 0);
    }
};

struct NodeObj : Base0, Base4 {
    NodeObj()
    {
        vptr4 = DerivedVtbl;
        vptr0 = &DerivedVtbl[2];
    }
};

NodeObj* ConstructNodeObj(NodeObj* self)
{
    self->vptr4 = BaseVtbl;
    self->vptr0 = &BaseVtbl[2];
    Sub8* s8 = &self->sub8;
    InitMember8(s8, 8, 12, ElemCtorA, ElemDtorA);
    s8->vptr = &Sub8Vtbl;
    float v = InitFloat;
    self->sub8.f20 = v;
    self->sub8.f24 = v;
    InitArray30(self->arr30, 3, 0, ElemCtorB, ElemDtorB);
    InitMember50(&self->sub50);
    self->sub50.vptr = &Sub50Vtbl;
    self->sub50.w10 = GlobalVal;
    self->sub50.w14 = 0;
    ResizeArray30(self->arr30, 0x14, 0);
    self->vptr4 = DerivedVtbl;
    self->vptr0 = &DerivedVtbl[2];
    return self;
}
}
