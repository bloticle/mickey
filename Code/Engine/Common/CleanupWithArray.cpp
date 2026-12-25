// Run base cleanup, two subobject cleanups at +0x3C/+0x48, and per-element cleanup on array at +0x54.

extern "C" {
void CleanupBase(void* self);
void CleanupSub(void* sub);
void CleanupElem(void* elem);

struct ElemArray {
    void** items;
    unsigned int count;
};

struct Owner {
    unsigned char pad00[0x3C];
    unsigned char subA[0x0C];
    unsigned char subB[0x0C];
    ElemArray* array;
};

void CleanupWithArray(Owner* self)
{
    CleanupBase(self);
    CleanupSub(self->subA);
    CleanupSub(self->subB);
    ElemArray* arr = self->array;
    if (arr != 0) {
        unsigned int count = arr->count;
        for (unsigned int i = 0; i < count; ++i) {
            void* elem = self->array->items[i];
            if (elem != 0)
                CleanupElem(elem);
        }
    }
}
}
