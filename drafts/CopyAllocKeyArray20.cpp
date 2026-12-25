// Allocate an array of 0x14-byte elements via NiNewArray + __construct_new_array and copy-init each.

extern "C" {
void* NiNewArray(unsigned int size, unsigned int* cookie);
void* __construct_new_array(void* ptr, void (*ctor)(void*), void (*dtor)(void*, int),
                            unsigned int elemSize, unsigned int count);
void ElemCtor(void* elem);
void ElemDtor(void* elem, int flags);
void ElemCopy(void* dst, const void* src);

void* CopyAllocKeyArray20(const void* src, unsigned int count)
{
    unsigned int cookie = 0;
    unsigned int num = count;
    char* arr = static_cast<char*>(__construct_new_array(
        NiNewArray(num * 0x14 + 0x10, &cookie),
        ElemCtor, ElemDtor, 0x14, num));
    char* cur = arr;
    for (unsigned int i = 0; i < num; ++i) {
        ElemCopy(cur, src);
        cur += 0x14;
    }
    return arr;
}
}
