// Scaleform GASGlobalContext::AddBuiltinClass / RegisterClassMember pattern (184 B).
struct MemberPad {
    int pad[3];
};

struct MemberHost : MemberPad {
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

struct ScriptVal {
    char pad[0x10];
};

struct FuncRef {
    char pad[8];
};

extern "C" {
int HasMember(void* map, void* key);
void MakeFuncRef(FuncRef* out, void* fn);
void SetMapEntry(void* map, void* key, FuncRef* val);
void DestroyFuncRef(FuncRef* ref, int mode);
void MakeScriptVal(ScriptVal* out, int type, void* key);
void DestroyScriptVal(ScriptVal* val, int mode);
void ClassCtor();

void Entry(char* ctx, void* env, MemberHost* host) {
    if (!HasMember(ctx + MAP_OFF, ctx + NAME_OFF)) {
        FuncRef ref;
        MakeFuncRef(&ref, reinterpret_cast<void*>(ClassCtor));
        SetMapEntry(ctx + MAP_OFF, ctx + NAME_OFF, &ref);
        DestroyFuncRef(&ref, -1);

        ScriptVal val;
        MakeScriptVal(&val, VAL_TYPE, ctx + NAME_OFF);
        unsigned char flags = 0;
        host->SetMemberRaw(env, ctx + NAME_OFF, &val, &flags);
        DestroyScriptVal(&val, -1);
    }
}
}
