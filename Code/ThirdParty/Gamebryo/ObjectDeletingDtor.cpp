// Gamebryo NiMemObject deleting destructor variants.
extern "C" {
void NiDeleteObject(void* ptr, unsigned int size);
#ifdef BASE_DTOR
void BaseDtor(void* self, int mode);
#endif
#ifdef MEMBER_DTOR
void MemberDtor(void* member, int mode);
#endif

#ifdef VARIANT_SIMPLE
void* Entry(void* self, int mode) {
    if (self) {
        if (mode > 0) {
            NiDeleteObject(self, OBJ_SIZE);
        }
    }
    return self;
}
#endif

#ifdef VARIANT_BASE
void* Entry(void* self, int mode) {
    if (self) {
        BaseDtor(self, 0);
        if (mode > 0) {
            NiDeleteObject(self, OBJ_SIZE);
        }
    }
    return self;
}
#endif

#ifdef VARIANT_INLINED_BASE
inline void DestroyBase(void* self) {
    if (self) {
        BaseDtor(self, 0);
    }
}

void* Entry(void* self, int mode) {
    if (self) {
        DestroyBase(self);
        if (mode > 0) {
            NiDeleteObject(self, OBJ_SIZE);
        }
    }
    return self;
}
#endif

#ifdef VARIANT_MEMBER_BASE
void* Entry(void* self, int mode) {
    if (self) {
        MemberDtor(static_cast<char*>(self) + MEMBER_OFF, 0);
        BaseDtor(self, 0);
        if (mode > 0) {
            NiDeleteObject(self, OBJ_SIZE);
        }
    }
    return self;
}
#endif
}
