// SEME4Q .text 8000E150..8000E1C0, .sdata 806FC520.
// The retail code passes the r2 small-data base as the second argument.
extern "C" {
extern unsigned char _eti_init_info[];
int __register_fragment(void*, void*);
void __unregister_fragment(int);
void __destroy_global_chain();

static int fragmentID = -2;

void __init_cpp_exceptions() {
    if (fragmentID == -2) {
#ifdef __MWERKS__
        register void* base;
        asm { mr base, r2 }
#else
        extern void* test_r2;
        void* base = test_r2;
#endif
        fragmentID = __register_fragment(_eti_init_info, base);
    }
}

void __fini_cpp_exceptions() {
    if (fragmentID != -2) {
        __unregister_fragment(fragmentID);
        fragmentID = -2;
    }
}

#ifdef __MWERKS__
__declspec(section ".ctors") void (*__init_cpp_exceptions_reference)() = __init_cpp_exceptions;
__declspec(section ".dtors") void (*__destroy_global_chain_reference)() = __destroy_global_chain;
__declspec(section ".dtors") void (*__fini_cpp_exceptions_reference)() = __fini_cpp_exceptions;
#endif
}
