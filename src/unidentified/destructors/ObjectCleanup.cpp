#include "NiSystem/NiMemObject.h"

// Wii deleting-destructor ABI. Mode zero tears down a base subobject.
// Positive modes also release the allocation. Class identities are unresolved.
extern "C" {
#ifdef BASE_CLEANUP
void BASE_CLEANUP(void*, int);
#endif
#ifdef CALLBACK_RELEASE
extern void (*releaseStorage)(void*);
#elif !defined(OBJECT_SIZE)
void releaseStorage(void*);
#endif

#ifdef MEMBER_CLEANUP
void MEMBER_CLEANUP(void*, int);
#endif

void* DestroyObject(void* object, int mode) {
    if (object) {
#ifdef BASE_CLEANUP
#ifdef MEMBER_CLEANUP
        MEMBER_CLEANUP(static_cast<char*>(object) + MEMBER_OFFSET, -1);
#endif
#ifdef INLINE_BASE
        if (object)
#endif
            BASE_CLEANUP(object, 0);
#endif
#ifdef CLEAR_SLOT
        static_cast<void**>(object)[CLEAR_SLOT] = 0;
#endif
        if (mode > 0) {
#ifdef OBJECT_SIZE
            NiDeleteObject(object, OBJECT_SIZE);
#else
            releaseStorage(object);
#endif
        }
    }
    return object;
}
}
