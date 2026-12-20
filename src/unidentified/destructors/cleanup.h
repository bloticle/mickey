// Provisional EM1 Wii runtime ABI reconstructed from the REL. Positive modes
// free storage. Base cleanup uses mode zero. Exact class names are unknown.
#include "NiSystem/NiMemObject.h"
#include "Components/PropertyDescriptor.h"

// Empty intermediate destructors each test their this pointer. Depth is
// inferred from nested null checks, not a verified class hierarchy.
template<int Depth> struct BaseCleanup {
    template<class Result, class Object> static inline void run(void* object, Result (*destroy)(Object*, int)) {
        if (object) BaseCleanup<Depth-1>::run(object, destroy);
    }
};
template<> struct BaseCleanup<0> {
    template<class Result, class Object> static inline void run(void* object, Result (*destroy)(Object*, int)) {
        destroy(static_cast<Object*>(object), 0);
    }
};

#define CLEANUP_BODY(name, bytes, baseDestroy, depth) \
    extern "C" void* name(void* object, int mode) { \
        if (object) { \
            BaseCleanup<depth>::run(object, baseDestroy); \
            if (mode > 0) NiDeleteObject(object, bytes); \
        } \
        return object; \
    }

#define DERIVED_DESTRUCTOR(name, bytes, baseDestroy, depth) \
    extern "C" void baseDestroy(void*, int); \
    CLEANUP_BODY(name, bytes, baseDestroy, depth)

#define PROPERTY_DESTRUCTOR(name, bytes, depth) \
    CLEANUP_BODY(name, bytes, DestroyDescriptor, depth)

#define LEAF_DESTRUCTOR(name, bytes) \
    extern "C" void* name(void* object, int mode) { \
        if (object && mode > 0) NiDeleteObject(object, bytes); \
        return object; \
    }
