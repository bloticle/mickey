#include <cassert>
extern "C" {
void __init_cpp_exceptions();
void __fini_cpp_exceptions();
unsigned char _eti_init_info[32];
static int registrations, removals, result = -2;
void* test_r2 = &result;
int __register_fragment(void* info, void* base) {
    assert(info == _eti_init_info && base == test_r2);
    ++registrations;
    return result;
}
void __unregister_fragment(int id) {
    assert(id == result);
    ++removals;
}
}

int main() {
    __fini_cpp_exceptions();
    __init_cpp_exceptions();
    __fini_cpp_exceptions();
    assert(registrations == 1 && removals == 0);
    for (int n = -1; n <= 1; ++n) {
        result = n;
        __init_cpp_exceptions();
        __init_cpp_exceptions();
        __fini_cpp_exceptions();
        __fini_cpp_exceptions();
        assert(registrations == n + 3 && removals == n + 2);
    }
}
