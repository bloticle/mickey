// Look up a target object from self, resolve self+0x3C handle, invoke vtable+0x2E8, and notify.

extern "C" {
struct EntityObj {
    unsigned char pad00[0x3C];
    unsigned int handle3C;
};

struct TargetVtbl {
    unsigned char pad00[0x2E8];
    void (*call2E8)(void* self, void* evt, void* param, int zero);
};

struct TargetObj {
    TargetVtbl* vtbl;
};

extern void* GlobalMgr;
extern unsigned char* GlobalEvent;

void* GetEntityHandle(EntityObj* self);
TargetObj* GetTarget(void* handle);
int IsTargetValid(void* handle);
void* LookupHandle(void* mgr, unsigned int* handlePtr);
void NotifyTarget(TargetObj* target);

static inline void* ResolveHandle(void* mgr, unsigned int* handlePtr)
{
    if (*handlePtr == 0)
        return 0;
    return LookupHandle(mgr, handlePtr);
}

void DispatchEntityEvent(EntityObj* self)
{
    TargetObj* target = 0;
    void* h = GetEntityHandle(self);
    if (h != 0) {
        target = GetTarget(h);
    }
    if (target != 0 && IsTargetValid(h)) {
        target->vtbl->call2E8(target, GlobalEvent + 4, ResolveHandle(GlobalMgr, &self->handle3C), 0);
        NotifyTarget(target);
    }
}
}
