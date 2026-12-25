// Query an indexed handle on a sub-object at offset -0x68 and write the double result.

extern "C" {
extern const double kNegOne;

struct ITarget {
    virtual ~ITarget();
    virtual void Slot1();
    virtual int GetKind();
};

struct SubPad {
    unsigned char pad[0x68];
};

struct SubObj : SubPad, ITarget {
};

void* GetArg(void* self, int index);
double EvalArg(void* arg, void* ctx);
unsigned int QuerySub(void* target);
void SetResult(void* out, double value);

struct Command {
    void* vptr;
    void* out;
    ITarget* target;
    unsigned char pad0C[0x0C];
    void* ctx;
    int argCount;
};

void QueryIndexedDouble(Command* self)
{
    ITarget* tgt = self->target;
    if (tgt != 0 && tgt->GetKind() == 4) {
        char* sub = reinterpret_cast<char*>(static_cast<SubObj*>(self->target));
        if (self->argCount >= 1) {
            int idx = static_cast<int>(EvalArg(GetArg(self, 0), self->ctx));
            if (idx < 0) {
                SetResult(self->out, kNegOne);
            } else {
                unsigned int val = QuerySub(*reinterpret_cast<void**>(sub + 0xA0));
                if (val != 0xFFFFFFFFu) {
                    SetResult(self->out, static_cast<double>(val));
                } else {
                    SetResult(self->out, kNegOne);
                }
            }
        }
    }
}
}
