// Static registration of Havok class metadata and serialization callbacks.
#include "Reflection/Reflection.h"

typedef Reflection::Class HkClass;
typedef Reflection::ClassMember HkClassMember;
typedef Reflection::ClassEnum HkClassEnum;

struct HkTypeInfo {
    const char* name;
    void (*finishLoadedObject)(void*, int);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
};

inline void* operator new(unsigned long, void* p) { return p; }

#ifndef NUM_ENUMS
#define NUM_ENUMS 0
#endif
#ifndef NUM_MEMBERS
#define NUM_MEMBERS 0
#endif
#ifndef FLAGS
#define FLAGS 0
#endif

extern "C" {
void HkClassCtor(HkClass* cls, const char* name, const HkClass* parent, int objSize,
                 const void* iface, int numIface, const HkClassEnum* enums, int numEnums,
                 const HkClassMember* members, int numMembers, const void* defaults,
                 const void* attrs, unsigned int flags, int version);
extern HkClass gClass;
extern const char gName[];
extern const HkClass gParent;
#ifdef HAS_ENUMS
extern const HkClassEnum gEnums[];
#define ENUMS_ARG gEnums
#else
#define ENUMS_ARG ((const HkClassEnum*)0)
#endif
#ifdef HAS_MEMBERS
extern const HkClassMember gMembers[];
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
extern HkTypeInfo gTypeInfo;
void CleanupFn(void*);
void FinishFn(void*, int);
extern const void* gVtable;
#ifdef HAS_BASE_VTABLE
extern const void* gBaseVtable;
#endif
#ifdef HAS_VTABLE2
extern const void* gVtable2;
#endif
#ifdef HAS_SUBCTOR
void SubCtor(void* sub, const int* flag);
#endif
}

#ifdef HAS_SHIFT_BASE
extern "C" int gShiftSrc;
#endif

// The probe retrieves the primary dispatch pointer with finishing disabled.
// Only the fields touched by the non-finishing path are modeled here.
struct HkFlag {
    int m_finishing;
    inline HkFlag(int v) : m_finishing(v) {}
};

struct TypeProbe {
    const void* vtbl;
#if PROBE_SIZE > 4
    char pad[PROBE_SIZE - 4];
#endif
    inline TypeProbe() {
#ifdef HAS_SUBCTOR
        int flag = 0;
#endif
#ifdef HAS_BASE_VTABLE
        vtbl = &gBaseVtable;
#endif
#ifdef HAS_SHAPE_BASE
        HkFlag sf(0);
        if (sf.m_finishing) {
            *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + SHAPE_TYPE_OFF) = 0;
        }
#elif defined(HAS_SHIFT_BASE)
        HkFlag sf(0);
        if (sf.m_finishing) {
            *reinterpret_cast<short*>(reinterpret_cast<char*>(this) + SHIFT_OFF) =
                static_cast<short>(gShiftSrc >> 16);
        }
#endif
#ifdef REF_COUNT_OFF
        *reinterpret_cast<short*>(reinterpret_cast<char*>(this) + REF_COUNT_OFF) = 1;
#endif
#ifndef VTABLE_AFTER_SUB
        const void* vtPtr = &gVtable;
        vtbl = vtPtr;
#endif
#ifdef HAS_VTABLE2
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(this) + VTABLE2_OFF) = &gVtable2;
#endif
#ifdef SHAPE_TYPE_VAL
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + SHAPE_TYPE_OFF) = SHAPE_TYPE_VAL;
#endif
#ifdef HAS_SUBCTOR
        SubCtor(reinterpret_cast<char*>(this) + SUB_OFF, &flag);
#endif
#ifdef VTABLE_AFTER_SUB
        vtbl = &gVtable;
#endif
    }
};

extern "C" void Entry() {
    HkClassCtor(&gClass, gName, &gParent, OBJ_SIZE, 0, 0, ENUMS_ARG, NUM_ENUMS,
                MEMBERS_ARG, NUM_MEMBERS, DEFAULTS_ARG, 0, FLAGS, 0);
    __attribute__((aligned(16))) char buf[PROBE_SIZE];
#ifdef HAS_SUBCTOR
    TypeProbe* dp = reinterpret_cast<TypeProbe*>(buf);
    if (dp) {
        int flag = 0;
#ifdef HAS_BASE_VTABLE
        const void* baseVtPtr = &gBaseVtable;
        dp->vtbl = baseVtPtr;
#endif
#ifdef REF_COUNT_OFF
        *reinterpret_cast<short*>(reinterpret_cast<char*>(dp) + REF_COUNT_OFF) = 1;
#endif
#ifndef VTABLE_AFTER_SUB
        const void* vtPtr = &gVtable;
        dp->vtbl = vtPtr;
#endif
        SubCtor(reinterpret_cast<char*>(dp) + SUB_OFF, &flag);
#ifdef VTABLE_AFTER_SUB
        dp->vtbl = &gVtable;
#endif
    }
#else
    new (buf) TypeProbe();
#endif
    const void* vt = *reinterpret_cast<const void**>(buf);
    gTypeInfo.name = gName;
    gTypeInfo.finishLoadedObject = FinishFn;
    gTypeInfo.cleanupLoadedObject = CleanupFn;
    gTypeInfo.vtable = vt;
}
