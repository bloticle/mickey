// Gamebryo NiObject::CreateObject streaming factory pattern (DOL & REL).
struct NiMemHint {
    unsigned int raw;
};

struct NiRefObject {
    virtual void Destroy(int mode) = 0; // +0x08
    unsigned int refCount;
};

extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
void* NiNewObject(unsigned int size, const NiMemHint* hint);
void* Ctor(void*);

void* Entry(const void** args, unsigned int numArgs) {
    NiRefObject* obj = 0;
    if (numArgs == 2 && args && *static_cast<const int*>(args[0]) == -1) {
        obj = static_cast<NiRefObject*>(const_cast<void*>(args[1]));
        unsigned int refs = obj->refCount;
        obj->Destroy(-1);
        if (obj) {
            Ctor(obj);
        }
        for (unsigned int i = 0; i < refs; ++i) {
            bool enabled = OSDisableInterrupts() != 0;
            obj->refCount++;
            OSRestoreInterrupts(enabled);
        }
    }
    if (!obj) {
        NiMemHint hint = {0};
        void* mem = NiNewObject(OBJ_SIZE, &hint);
        if (mem) {
            mem = Ctor(mem);
        }
        obj = static_cast<NiRefObject*>(mem);
    }
    return obj;
}
}
