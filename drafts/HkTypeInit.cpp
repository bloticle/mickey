// Havok hkClass + hkTypeInfo static initializer (3 x 228 B = 684 B DOL).

extern "C" {
extern char TypeName[];
extern void* ParentClass;
extern void* GlobalPtr;
extern void* MemberTable[];
extern void* TargetClass;
extern void* TypeVtbl;
extern void* TypeInfo[];

void FinishFn();
void CleanupFn();

void InitHkClass(void* cls, const char* name, void* parent, int size,
                 void* interfaces, int numInterfaces, void* enums, int numEnums,
                 void* members, int numMembers, void* defaults, void* attrs,
                 int flags, int version);

struct DummyObj {
    void* vptr;
    unsigned char pad[0x20];
};

static inline void InitDummy(DummyObj* obj)
{
    if (obj != 0) {
        obj->vptr = &TypeVtbl;
    }
}

void HkTypeInit()
{
    void* g = GlobalPtr;
    MemberTable[0x20 / 4] = g;
    void* t = MemberTable;
    InitHkClass(&TargetClass, TypeName, &ParentClass, 0x18,
                0, 0, 0, 0,
                t, 2, 0, 0, 0, 1);

    __attribute__((aligned(16))) DummyObj dummy;
    InitDummy(&dummy);
    TypeInfo[0] = TypeName;
    TypeInfo[1] = reinterpret_cast<void*>(FinishFn);
    TypeInfo[2] = reinterpret_cast<void*>(CleanupFn);
    TypeInfo[3] = dummy.vptr;
}
}
