// Gamebryo deleting destructor destroying 1..2 NiNewArray members via __destroy_new_array2 + NiDeleteArray.
extern "C" {
void DestroyNewArray2(void* arr, void (*dtor)(void*, int), void (*freeFn)(void*), int flag);
void NiDeleteArray(void* arr);
void NiDeleteObject(void* obj, unsigned int size);
#ifdef HAS_VTABLE
extern const void* gVtable;
#endif
#ifndef NO_BASE
void BaseDtor(void* self, int mode);
#endif
void ElemDtor0(void* elem, int mode);
#ifdef ARR1_OFF
#ifdef SAME_DTOR
#define ElemDtor1 ElemDtor0
#else
void ElemDtor1(void* elem, int mode);
#endif
#endif

void* Entry(char* self, int mode) {
    if (self) {
#ifdef HAS_VTABLE
        *reinterpret_cast<const void**>(self) = &gVtable;
#endif
        DestroyNewArray2(*reinterpret_cast<void**>(self + ARR0_OFF), ElemDtor0, NiDeleteArray, 1);
#ifdef ARR1_OFF
        DestroyNewArray2(*reinterpret_cast<void**>(self + ARR1_OFF), ElemDtor1, NiDeleteArray, 1);
#endif
#ifndef NO_BASE
        BaseDtor(self, 0);
#endif
        if (mode > 0) {
            NiDeleteObject(self, OBJ_SIZE);
        }
    }
    return self;
}
}
