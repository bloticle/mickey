#include "cleanup.h"

// The member begins immediately after the dispatch pointer. Its cleanup uses
// mode -1, followed by base cleanup with mode zero. The outermost destructor
// alone decides whether to release the allocation.
extern "C" void fn_1_80C5C(void*, int);

inline void DestroyContents(void* object, void (*destroyMember)(void*, int)) {
    if (object) {
        destroyMember(static_cast<char*>(object) + 4, -1);
        fn_1_80C5C(object, 0);
    }
}

#define MEMBER_DESTRUCTOR(name, bytes, destroyMember) \
    extern "C" void destroyMember(void*, int); \
    extern "C" void* name(void* object, int mode) { \
        if (object) { \
            DestroyContents(object, destroyMember); \
            if (mode > 0) NiDeleteObject(object, bytes); \
        } \
        return object; \
    }

#include "MemberLayout.h"
