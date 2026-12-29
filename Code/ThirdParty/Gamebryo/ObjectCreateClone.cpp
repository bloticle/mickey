// Gamebryo NiObject::CreateClone(NiCloningProcess&) (DOL & REL).
extern "C" {
void* NiNewObject(unsigned int size, unsigned int* tag);
#ifdef HAS_CTOR
void BaseCtor(void* self);
#endif
#ifdef SUB_CTOR0
void SUB_CTOR0(void* self);
#endif
#ifdef HAS_VTABLE
extern const void* gVtable;
#endif
#ifdef HAS_FLOAT0
extern const float gFloat0;
#endif
void CopyMembers(void* self, void* dst, void* cloning);

void* Entry(void* self, void* cloning) {
    unsigned int tag = 0;
    char* dst = static_cast<char*>(NiNewObject(OBJ_SIZE, &tag));
    if (dst) {
#ifdef HAS_CTOR
        BaseCtor(dst);
#endif
#ifdef HAS_VTABLE
        *reinterpret_cast<const void**>(dst) = &gVtable;
#endif
#ifdef SUB_CTOR0
        SUB_CTOR0(dst + SUB_OFF0);
#endif
#ifdef Z0_W
        *reinterpret_cast<unsigned int*>(dst + Z0_W) = Z0_VAL;
#elif defined(Z0_H)
        *reinterpret_cast<unsigned short*>(dst + Z0_H) = Z0_VAL;
#elif defined(Z0_B)
        *reinterpret_cast<unsigned char*>(dst + Z0_B) = Z0_VAL;
#elif defined(Z0_F)
        *reinterpret_cast<float*>(dst + Z0_F) = gFloat0;
#endif
#ifdef Z1_W
        *reinterpret_cast<unsigned int*>(dst + Z1_W) = Z1_VAL;
#elif defined(Z1_H)
        *reinterpret_cast<unsigned short*>(dst + Z1_H) = Z1_VAL;
#elif defined(Z1_B)
        *reinterpret_cast<unsigned char*>(dst + Z1_B) = Z1_VAL;
#elif defined(Z1_F)
        *reinterpret_cast<float*>(dst + Z1_F) = gFloat0;
#endif
#ifdef Z2_W
        *reinterpret_cast<unsigned int*>(dst + Z2_W) = Z2_VAL;
#elif defined(Z2_H)
        *reinterpret_cast<unsigned short*>(dst + Z2_H) = Z2_VAL;
#elif defined(Z2_B)
        *reinterpret_cast<unsigned char*>(dst + Z2_B) = Z2_VAL;
#elif defined(Z2_F)
        *reinterpret_cast<float*>(dst + Z2_F) = gFloat0;
#endif
#ifdef Z3_W
        *reinterpret_cast<unsigned int*>(dst + Z3_W) = Z3_VAL;
#elif defined(Z3_H)
        *reinterpret_cast<unsigned short*>(dst + Z3_H) = Z3_VAL;
#elif defined(Z3_B)
        *reinterpret_cast<unsigned char*>(dst + Z3_B) = Z3_VAL;
#elif defined(Z3_F)
        *reinterpret_cast<float*>(dst + Z3_F) = gFloat0;
#endif
#ifdef Z4_W
        *reinterpret_cast<unsigned int*>(dst + Z4_W) = Z4_VAL;
#elif defined(Z4_H)
        *reinterpret_cast<unsigned short*>(dst + Z4_H) = Z4_VAL;
#elif defined(Z4_B)
        *reinterpret_cast<unsigned char*>(dst + Z4_B) = Z4_VAL;
#elif defined(Z4_F)
        *reinterpret_cast<float*>(dst + Z4_F) = gFloat0;
#endif
#ifdef Z5_W
        *reinterpret_cast<unsigned int*>(dst + Z5_W) = Z5_VAL;
#elif defined(Z5_H)
        *reinterpret_cast<unsigned short*>(dst + Z5_H) = Z5_VAL;
#elif defined(Z5_B)
        *reinterpret_cast<unsigned char*>(dst + Z5_B) = Z5_VAL;
#elif defined(Z5_F)
        *reinterpret_cast<float*>(dst + Z5_F) = gFloat0;
#endif
    }
    CopyMembers(self, dst, cloning);
    return dst;
}
}
