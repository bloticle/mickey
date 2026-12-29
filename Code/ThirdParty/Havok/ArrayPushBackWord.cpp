// Havok hkArray<T*>::pushBack pattern (32-bit element).
struct HkArrayWord {
    unsigned int* data;
    int size;
    int capacityAndFlags;
};

struct MemoryRouter {
    char pad[0x10];
    void* heap;
};

struct ArrayHost {
    char pad[ARRAY_OFF];
    HkArrayWord arr;
};

extern "C" {
MemoryRouter* GetMemoryRouter();
void ReserveMore(void* alloc, HkArrayWord* arr, int elemSize);

void Entry(ArrayHost* self, unsigned int value) {
    void* alloc = GetMemoryRouter()->heap;
    if (self->arr.size == (self->arr.capacityAndFlags & 0x3FFFFFFF)) {
        ReserveMore(alloc, &self->arr, 4);
    }
    self->arr.data[self->arr.size] = value;
    self->arr.size++;
}
}
