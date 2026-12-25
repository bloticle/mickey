// Check a candidate collision body at arg+BODY_OFF against self's filter and invoke the
// collision-matrix dispatch callback if accepted; always return self->output->distance.

extern "C" {
struct hkBool {
    signed char val;
    operator unsigned int() const { return static_cast<unsigned int>((-val) | val) >> 31; }
};

struct Shape {
    unsigned char pad00[0x0C];
    unsigned int typeOffset;
};

struct Body {
    Shape* shape;
};

struct Arg {
    unsigned char pad00[BODY_OFF];
    Body* body;
};

struct Filter {
    virtual void Slot0();
    virtual hkBool Accept(Body* selfBody, Body* otherBody);
};

struct Output {
    unsigned int pad00;
    float distance;
};

typedef void (*DispatchFn)(Body* a, Body* b, void* ctx, Output* out, void* extra);

struct Context {
    unsigned char pad00[0x14];
    Filter* filter;
    Output* output;
    void* extra;
    Body* selfBody;
    unsigned int selfType;
    unsigned char pad28[0x08];
    unsigned char dispatchBase[0x9AC];
};

float NarrowphasePairDispatch(Context* ctx, const Arg* arg)
{
    Shape* shape;
    Body* other = arg->body;
    shape = other->shape;
    if (shape != 0 && ctx->selfBody != other) {
        if (ctx->filter->Accept(ctx->selfBody, other)) {
            unsigned char* base = *reinterpret_cast<unsigned char**>(ctx->dispatchBase);
            unsigned char* row = base + (ctx->selfType << 5);
            unsigned char idx = row[shape->typeOffset + 0x1A0];
            DispatchFn fn = *reinterpret_cast<DispatchFn*>(
                base + idx * 0x14 + 0x9AC);
            fn(ctx->selfBody, other, ctx->dispatchBase, ctx->output, ctx->extra);
        }
    }
    return ctx->output->distance;
}
}
