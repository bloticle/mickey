// MouseTrap/Engine component factory (REL): allocates with NiNewObject, constructs base and
// subobjects, initializes primary and multiple-inheritance vtables, initializes fields, and optionally upcasts.
extern "C" {
void* NiNewObject(unsigned int size, unsigned int* tag);
extern const void* gVtable;
extern char gTypeA[];
extern char gTypeB[];
#ifdef HAS_ARG1
void BaseCtor(void* self, void* typeA, void* typeB, int typeId, void* arg1);
#else
void BaseCtor(void* self, void* typeA, void* typeB, int typeId);
#endif
#ifdef PRE_CTOR
void PRE_CTOR(void* self);
#endif
#ifdef POST_CTOR0
void POST_CTOR0(void* self);
#endif
#ifdef POST_CTOR1
void POST_CTOR1(void* self);
#endif
#ifdef AFTER_VTBL_CTOR0
#ifdef AFTER_VTBL_A2
void AFTER_VTBL_CTOR0(void* self, int a1, int a2);
#elif defined(AFTER_VTBL_A1)
void AFTER_VTBL_CTOR0(void* self, int a1);
#else
void AFTER_VTBL_CTOR0(void* self);
#endif
#endif
#ifdef AFTER_VTBL_CTOR1
void AFTER_VTBL_CTOR1(void* self);
#endif
#ifdef HAS_FLOAT0
extern const float gFloat0;
#endif
#ifdef HAS_FLOAT1
extern const float gFloat1;
#endif
}

#ifndef BASE_OFF
#define BASE_OFF 0
#endif

extern "C" void* Entry(
#ifdef HAS_ARG1
    void*, void* arg1
#endif
) {
    unsigned int tag = 0;
    char* obj = static_cast<char*>(NiNewObject(OBJ_SIZE, &tag));
    if (obj) {
#ifdef PRE_CTOR
        PRE_CTOR(obj);
#endif
#ifdef HAS_ARG1
        BaseCtor(obj + BASE_OFF, gTypeA, gTypeB, TYPE_ID, arg1);
#else
        BaseCtor(obj + BASE_OFF, gTypeA, gTypeB, TYPE_ID);
#endif
#ifdef POST_CTOR0
        POST_CTOR0(obj + POST_OFF0);
#endif
#ifdef POST_CTOR1
        POST_CTOR1(obj + POST_OFF1);
#endif
        const char* vt = reinterpret_cast<const char*>(&gVtable);
        *reinterpret_cast<const void**>(obj) = vt;
#ifdef V2_OBJ
        *reinterpret_cast<const void**>(obj + V2_OBJ) = vt + V2_TBL;
#endif
#ifdef V3_OBJ
        *reinterpret_cast<const void**>(obj + V3_OBJ) = vt + V3_TBL;
#endif
#ifdef V4_OBJ
        *reinterpret_cast<const void**>(obj + V4_OBJ) = vt + V4_TBL;
#endif
#ifdef AFTER_VTBL_CTOR0
#ifdef AFTER_VTBL_A2
        AFTER_VTBL_CTOR0(obj + AFTER_VTBL_OFF0, AFTER_VTBL_A1, AFTER_VTBL_A2);
#elif defined(AFTER_VTBL_A1)
        AFTER_VTBL_CTOR0(obj + AFTER_VTBL_OFF0, AFTER_VTBL_A1);
#else
        AFTER_VTBL_CTOR0(obj + AFTER_VTBL_OFF0);
#endif
#endif
#ifdef AFTER_VTBL_CTOR1
        AFTER_VTBL_CTOR1(obj + AFTER_VTBL_OFF1);
#endif
#ifdef Z0_W
        *reinterpret_cast<unsigned int*>(obj + Z0_W) = Z0_VAL;
#elif defined(Z0_H)
        *reinterpret_cast<unsigned short*>(obj + Z0_H) = Z0_VAL;
#elif defined(Z0_B)
        *reinterpret_cast<unsigned char*>(obj + Z0_B) = Z0_VAL;
#elif defined(Z0_F)
        *reinterpret_cast<float*>(obj + Z0_F) = Z0_FVAL;
#endif
#ifdef Z1_W
        *reinterpret_cast<unsigned int*>(obj + Z1_W) = Z1_VAL;
#elif defined(Z1_H)
        *reinterpret_cast<unsigned short*>(obj + Z1_H) = Z1_VAL;
#elif defined(Z1_B)
        *reinterpret_cast<unsigned char*>(obj + Z1_B) = Z1_VAL;
#elif defined(Z1_F)
        *reinterpret_cast<float*>(obj + Z1_F) = Z1_FVAL;
#endif
#ifdef Z2_W
        *reinterpret_cast<unsigned int*>(obj + Z2_W) = Z2_VAL;
#elif defined(Z2_H)
        *reinterpret_cast<unsigned short*>(obj + Z2_H) = Z2_VAL;
#elif defined(Z2_B)
        *reinterpret_cast<unsigned char*>(obj + Z2_B) = Z2_VAL;
#elif defined(Z2_F)
        *reinterpret_cast<float*>(obj + Z2_F) = Z2_FVAL;
#endif
#ifdef Z3_W
        *reinterpret_cast<unsigned int*>(obj + Z3_W) = Z3_VAL;
#elif defined(Z3_H)
        *reinterpret_cast<unsigned short*>(obj + Z3_H) = Z3_VAL;
#elif defined(Z3_B)
        *reinterpret_cast<unsigned char*>(obj + Z3_B) = Z3_VAL;
#elif defined(Z3_F)
        *reinterpret_cast<float*>(obj + Z3_F) = Z3_FVAL;
#endif
#ifdef Z4_W
        *reinterpret_cast<unsigned int*>(obj + Z4_W) = Z4_VAL;
#elif defined(Z4_H)
        *reinterpret_cast<unsigned short*>(obj + Z4_H) = Z4_VAL;
#elif defined(Z4_B)
        *reinterpret_cast<unsigned char*>(obj + Z4_B) = Z4_VAL;
#elif defined(Z4_F)
        *reinterpret_cast<float*>(obj + Z4_F) = Z4_FVAL;
#endif
#ifdef Z5_W
        *reinterpret_cast<unsigned int*>(obj + Z5_W) = Z5_VAL;
#elif defined(Z5_H)
        *reinterpret_cast<unsigned short*>(obj + Z5_H) = Z5_VAL;
#elif defined(Z5_B)
        *reinterpret_cast<unsigned char*>(obj + Z5_B) = Z5_VAL;
#elif defined(Z5_F)
        *reinterpret_cast<float*>(obj + Z5_F) = Z5_FVAL;
#endif
#ifdef Z6_W
        *reinterpret_cast<unsigned int*>(obj + Z6_W) = Z6_VAL;
#elif defined(Z6_H)
        *reinterpret_cast<unsigned short*>(obj + Z6_H) = Z6_VAL;
#elif defined(Z6_B)
        *reinterpret_cast<unsigned char*>(obj + Z6_B) = Z6_VAL;
#elif defined(Z6_F)
        *reinterpret_cast<float*>(obj + Z6_F) = Z6_FVAL;
#endif
#ifdef Z7_W
        *reinterpret_cast<unsigned int*>(obj + Z7_W) = Z7_VAL;
#elif defined(Z7_H)
        *reinterpret_cast<unsigned short*>(obj + Z7_H) = Z7_VAL;
#elif defined(Z7_B)
        *reinterpret_cast<unsigned char*>(obj + Z7_B) = Z7_VAL;
#elif defined(Z7_F)
        *reinterpret_cast<float*>(obj + Z7_F) = Z7_FVAL;
#endif
#ifdef Z8_W
        *reinterpret_cast<unsigned int*>(obj + Z8_W) = Z8_VAL;
#elif defined(Z8_H)
        *reinterpret_cast<unsigned short*>(obj + Z8_H) = Z8_VAL;
#elif defined(Z8_B)
        *reinterpret_cast<unsigned char*>(obj + Z8_B) = Z8_VAL;
#elif defined(Z8_F)
        *reinterpret_cast<float*>(obj + Z8_F) = Z8_FVAL;
#endif
#ifdef Z9_W
        *reinterpret_cast<unsigned int*>(obj + Z9_W) = Z9_VAL;
#elif defined(Z9_H)
        *reinterpret_cast<unsigned short*>(obj + Z9_H) = Z9_VAL;
#elif defined(Z9_B)
        *reinterpret_cast<unsigned char*>(obj + Z9_B) = Z9_VAL;
#elif defined(Z9_F)
        *reinterpret_cast<float*>(obj + Z9_F) = Z9_FVAL;
#endif
    }
#ifdef RET_OFF
    if (obj) {
        obj += RET_OFF;
    }
#endif
    return obj;
}
