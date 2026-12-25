// Release `count` consecutive RetainedPointer entries, checking each pointer for null.
#include "Containers/RetainedPointer.h"

extern "C" {
void ReleaseRetainedArray(void* /*unused*/, RetainedPointer* items, int count)
{
    RetainedPointer* cur = items;
    RetainedObject* obj;
    int i;
    for (i = 0; i < count; ++i) {
        if (cur != 0) {
            obj = cur->object;
            if (obj != 0)
                obj->Release();
        }
        ++cur;
    }
}
}
