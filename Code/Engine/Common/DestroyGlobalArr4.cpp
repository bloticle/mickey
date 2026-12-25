// Call __destroy_arr(&GlobalArr, ElemDtor, 4, ARR_COUNT).

#ifndef ARR_COUNT
#define ARR_COUNT 4
#endif

extern "C" {
extern char GlobalArr;
void ElemDtor(void* obj);
void __destroy_arr(void* arr, void (*dtor)(void*), unsigned int elemSize, unsigned int count);

void DestroyGlobalArr4()
{
    __destroy_arr(&GlobalArr, ElemDtor, 4, ARR_COUNT);
}
}
