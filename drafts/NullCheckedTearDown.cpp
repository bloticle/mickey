// Null-checked tail-call to array teardown helper with two callbacks and trailing 0.

extern "C" {
void TearDown(void* arr, void (*fn1)(void*), void (*fn2)(void*), int zero);
void Callback1(void*);
void Callback2(void*);

void NullCheckedTearDown(void* /*self*/, void* arr)
{
    if (arr == 0)
        return;
    TearDown(arr, Callback1, Callback2, 0);
}
}
