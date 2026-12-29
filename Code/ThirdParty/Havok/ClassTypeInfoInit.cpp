// Havok hkClass + hkTypeInfo static initializer patterns (DOL).
struct HkClass;
struct HkClassMember {
    void* words[32];
};
struct HkClassEnum;

struct HkTypeInfo {
    const char* name;
    void (*finishLoadedObject)(void*, int);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
};

inline void* operator new(unsigned long, void* p) { return p; }

#ifndef NAME_OFF
#define NAME_OFF 0
#endif
#ifndef NUM_IFACE
#define NUM_IFACE 0
#endif
#ifndef NUM_ENUMS
#define NUM_ENUMS 0
#endif
#ifndef NUM_MEMBERS
#define NUM_MEMBERS 0
#endif
#ifndef FLAGS
#define FLAGS 0
#endif
#ifndef VERSION
#define VERSION 0
#endif

extern "C" {
void HkClassCtor(HkClass* cls, const char* name, const HkClass* parent, int objSize,
                 const void* iface, int numIface, const HkClassEnum* enums, int numEnums,
                 const HkClassMember* members, int numMembers, const void* defaults,
                 const void* attrs, unsigned int flags, int version);
extern HkClass gClass;
extern const char gName[];
#ifdef HAS_PARENT
extern const HkClass gParent;
#define PARENT_ARG (&gParent)
#else
#define PARENT_ARG ((const HkClass*)0)
#endif
#ifdef HAS_ENUMS
extern const HkClassEnum gEnums[];
#define ENUMS_ARG gEnums
#else
#define ENUMS_ARG ((const HkClassEnum*)0)
#endif
#ifdef HAS_MEMBERS
#ifdef HAS_PATCH0
extern HkClassMember gMembers[];
extern void* gPatch0;
#ifdef HAS_PATCH1
extern void* gPatch1;
#endif
#ifdef HAS_PATCH2
extern void* gPatch2;
#endif
#else
extern const HkClassMember gMembers[];
#endif
#define MEMBERS_ARG gMembers
#else
#define MEMBERS_ARG ((const HkClassMember*)0)
#endif
#ifdef HAS_DEFAULTS
extern const void* gDefaults;
#define DEFAULTS_ARG (&gDefaults)
#else
#define DEFAULTS_ARG ((const void*)0)
#endif
#ifdef HAS_ATTRS
extern const void* gAttrs;
#define ATTRS_ARG (&gAttrs)
#else
#define ATTRS_ARG ((const void*)0)
#endif

#ifndef NO_TYPEINFO
extern HkTypeInfo gTypeInfo;
void CleanupFn(void*);
#ifdef HAS_FINISH
void FinishFn(void*, int);
#define NO_DUMMY_FINISH FinishFn
#else
#define NO_DUMMY_FINISH ((void (*)(void*, int))0)
#endif
#ifndef NO_DUMMY
#ifndef HAS_FINISH
void FinishFn(void*, int);
#endif
#ifdef HAS_DUMMY_CTOR
void DummyCtor(void* obj, const int* flag);
#else
extern const void* gVtable;
#ifdef HAS_SUBCTOR
void SubCtor(void* sub, const int* flag);
extern const void* gBaseVtable;
#elif defined(HAS_MEMCTOR)
void SubCtor(void* sub, const int* flag);
#endif
#endif
#endif
#endif
}

#if !defined(NO_TYPEINFO) && !defined(NO_DUMMY)
#ifdef HAS_MEMCTOR
struct DummyObj {
    const void* vtbl;
#if DUMMY_SIZE > 4
    char pad[DUMMY_SIZE - 4];
#endif
    inline DummyObj(int flag) {
        vtbl = &gVtable;
        SubCtor(reinterpret_cast<char*>(this) + SUB_OFF, &flag);
#ifdef SUB_OFF2
        SubCtor(reinterpret_cast<char*>(this) + SUB_OFF2, &flag);
#endif
#ifdef SUB_OFF3
        SubCtor(reinterpret_cast<char*>(this) + SUB_OFF3, &flag);
#endif
    }
};
#else
struct DummyObj {
    const void* vtbl;
#if DUMMY_SIZE > 4
    char pad[DUMMY_SIZE - 4];
#endif
    inline DummyObj() {
#ifdef HAS_DUMMY_CTOR
        int flag = 0;
        DummyCtor(this, &flag);
#elif defined(HAS_SUBCTOR)
        int flag = 0;
        vtbl = &gBaseVtable;
        SubCtor(reinterpret_cast<char*>(this) + SUB_OFF, &flag);
        vtbl = &gVtable;
#else
        vtbl = &gVtable;
#endif
    }
};
#endif
#endif

extern "C" void Entry() {
#ifdef HAS_PATCH0
    gMembers[0].words[PATCH0_OFF / 4] = gPatch0;
#ifdef HAS_PATCH1
    gMembers[0].words[PATCH1_OFF / 4] = gPatch1;
#endif
#ifdef HAS_PATCH2
    gMembers[0].words[PATCH2_OFF / 4] = gPatch2;
#endif
#endif
    HkClassCtor(&gClass, gName + NAME_OFF, PARENT_ARG, OBJ_SIZE,
                0, NUM_IFACE, ENUMS_ARG, NUM_ENUMS,
                MEMBERS_ARG, NUM_MEMBERS, DEFAULTS_ARG, ATTRS_ARG, FLAGS, VERSION);
#ifndef NO_TYPEINFO
#ifdef NO_DUMMY
    gTypeInfo.name = gName + NAME_OFF;
    gTypeInfo.finishLoadedObject = NO_DUMMY_FINISH;
    gTypeInfo.cleanupLoadedObject = CleanupFn;
    gTypeInfo.vtable = 0;
#else
    __attribute__((aligned(16))) char buf[DUMMY_SIZE];
#ifdef HAS_MEMCTOR
    new (buf) DummyObj(0);
#else
    new (buf) DummyObj();
#endif
    const void* vt = *reinterpret_cast<const void**>(buf);
    gTypeInfo.name = gName + NAME_OFF;
    gTypeInfo.finishLoadedObject = FinishFn;
    gTypeInfo.cleanupLoadedObject = CleanupFn;
    gTypeInfo.vtable = vt;
#endif
#endif
}
