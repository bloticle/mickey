// Scaleform GASGlobalContext::InitClassProto pattern (292 B).
struct TargetPad {
    int pad[3];
};

struct TargetObj : TargetPad {
    virtual void Pad00() = 0; virtual void Pad04() = 0; virtual void Pad08() = 0; virtual void Pad0C() = 0;
    virtual void Pad10() = 0; virtual void Pad14() = 0; virtual void Pad18() = 0; virtual void Pad1C() = 0;
    virtual void Pad20() = 0; virtual void Pad24() = 0; virtual void Pad28() = 0; virtual void Pad2C() = 0;
    virtual void Pad30() = 0; virtual void Pad34() = 0; virtual void Pad38() = 0; virtual void Pad3C() = 0;
    virtual void Pad40() = 0; virtual void Pad44() = 0; virtual void Pad48() = 0; virtual void Pad4C() = 0;
    virtual void Pad50() = 0; virtual void Pad54() = 0; virtual void Pad58() = 0; virtual void Pad5C() = 0;
    virtual void Pad60() = 0; virtual void Pad64() = 0; virtual void Pad68() = 0; virtual void Pad6C() = 0;
    virtual void Pad70() = 0; virtual void Pad74() = 0; virtual void Pad78() = 0; virtual void Pad7C() = 0;
    virtual void Pad80() = 0; virtual void Pad84() = 0;
    virtual void SetMemberRaw(void*, void*, void*, void*) = 0; // +0x90
};

struct ClassDesc {
    void* ctorObj;
    void* protoObj;
    unsigned char flag;
};

struct Context {
    char pad00[0x54];
    char nameSlot[0x234];
    void* heap;       // +0x288
    char pad28C[0x14];
    TargetObj* global; // +0x2A0
};

struct EnvRef {
    Context* ctx;
    unsigned char flag;
};

struct ProtoPtr {
    void* ptr;
};

struct ValBox {
    char pad[0x10];
};

extern "C" {
void* AllocObj(void* heap, unsigned int size, int align);
void* CtorA(void* mem, EnvRef* env);
void* GetProtoBase(Context* ctx, int idx);
void* CtorB(void* mem, EnvRef* env, void* base, ClassDesc* desc);
void CopyPtr(ProtoPtr* dst, ProtoPtr* src);
void SetProto(Context* ctx, int slot, ProtoPtr* ptr);
void ReleasePtr(ProtoPtr* ptr, int mode);
void MakeVal(ValBox* out, ClassDesc* desc);
void DestroyVal(ValBox* val, int mode);

void Entry(ClassDesc* desc, Context* ctx) {
    EnvRef env;
    env.ctx = ctx;
    env.flag = 8;

    void* a = AllocObj(ctx->heap, SIZE_A, 0);
    if (a) {
        a = CtorA(a, &env);
    }
    desc->flag = 0;
    desc->ctorObj = a;
    desc->protoObj = 0;

    void* b = AllocObj(ctx->heap, SIZE_B, 0);
    if (b) {
        b = CtorB(b, &env, GetProtoBase(ctx, PROTO_BASE_IDX), desc);
    }
    ProtoPtr p;
    p.ptr = b;
    ProtoPtr copy;
    CopyPtr(&copy, &p);
    SetProto(ctx, PROTO_SLOT, &copy);
    ReleasePtr(&copy, -1);

    ValBox val;
    MakeVal(&val, desc);
    unsigned char flags = 0;
    TargetObj* global = *reinterpret_cast<TargetObj**>(reinterpret_cast<char*>(ctx) + GLOBAL_OFF);
    global->SetMemberRaw(&env, reinterpret_cast<char*>(ctx) + NAME_OFF, &val, &flags);
    DestroyVal(&val, -1);
    ReleasePtr(&p, -1);
}
}
