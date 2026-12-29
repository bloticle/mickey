// Gamebryo NiObject deleting destructor with one NiPointer<T> member.
extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
void BaseDtor(void* self, int mode);
void NiDeleteObject(void* ptr, unsigned int size);
}

struct NiRefObject {
    virtual void Pad00() = 0; // +0x08
    virtual void DeleteThis() = 0; // +0x0C
    unsigned int refCount;
};

struct NiSmartPtr {
    NiRefObject* ptr;
};

static inline void DestroySmartPtr(NiSmartPtr* p) {
    if (p) {
        NiRefObject* obj = p->ptr;
        if (obj) {
            int enabled = OSDisableInterrupts();
            unsigned int count = --obj->refCount;
            OSRestoreInterrupts(enabled != 0);
            if (count == 0) {
                obj->DeleteThis();
            }
        }
    }
}

struct RefPtrHost {
    char pad[PTR_OFF];
    NiSmartPtr member;
#ifdef PTR_OFF2
#if PTR_OFF2 > PTR_OFF + 4
    char pad2[PTR_OFF2 - PTR_OFF - 4];
#endif
    NiSmartPtr member2;
#endif
#ifdef PTR_OFF3
#if PTR_OFF3 > PTR_OFF2 + 4
    char pad3[PTR_OFF3 - PTR_OFF2 - 4];
#endif
    NiSmartPtr member3;
#endif
};

extern "C" {
void* Entry(RefPtrHost* self, int mode) {
    if (self) {
#ifdef PTR_OFF3
        DestroySmartPtr(&self->member3);
#endif
#ifdef PTR_OFF2
        DestroySmartPtr(&self->member2);
#endif
        DestroySmartPtr(&self->member);
        BaseDtor(self, 0);
        if (mode > 0) {
            NiDeleteObject(self, OBJ_SIZE);
        }
    }
    return self;
}
}
