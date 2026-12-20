// Provisional EM1 Wii runtime ABI reconstructed from the REL. Positive modes
// free storage. Base cleanup uses mode zero. Exact class names are unknown.
extern "C" void fn_804FFC94(void* storage, unsigned size);

// Empty intermediate destructors each test their this pointer. Depth is
// inferred from nested null checks, not a verified class hierarchy.
template<int Depth> struct BaseCleanup {
    static inline void run(void* object, void (*destroy)(void*, int)) {
        if (object) BaseCleanup<Depth-1>::run(object, destroy);
    }
};
template<> struct BaseCleanup<0> {
    static inline void run(void* object, void (*destroy)(void*, int)) {
        destroy(object, 0);
    }
};

#define DERIVED_DESTRUCTOR(name, bytes, baseDestroy, depth) \
    extern "C" void baseDestroy(void*, int); \
    extern "C" void* name(void* object, int mode) { \
        if (object) { \
            BaseCleanup<depth>::run(object, baseDestroy); \
            if (mode > 0) fn_804FFC94(object, bytes); \
        } \
        return object; \
    }

#define LEAF_DESTRUCTOR(name, bytes) \
    extern "C" void* name(void* object, int mode) { \
        if (object && mode > 0) fn_804FFC94(object, bytes); \
        return object; \
    }
