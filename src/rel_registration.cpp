extern "C" {
extern int lbl_1_data_0;
int __register_fragment(void*, void*);
void __unregister_fragment(int);
void fn_1_70(void**, void**);
void __init_cpp_exceptions() {
    if (lbl_1_data_0 == -2) {
        void *base, *info;
        fn_1_70(&info, &base);
        lbl_1_data_0 = __register_fragment(info, base);
    }
}
void __fini_cpp_exceptions() {
    if (lbl_1_data_0 != -2) {
        __unregister_fragment(lbl_1_data_0);
        lbl_1_data_0 = -2;
    }
}
__declspec(section ".ctors") void (*__init_cpp_exceptions_reference)() = __init_cpp_exceptions;
__declspec(section ".dtors") void (*__fini_cpp_exceptions_reference)() = __fini_cpp_exceptions;
}
