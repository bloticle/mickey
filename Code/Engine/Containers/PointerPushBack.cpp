// Append a plain four-byte value to a growable array, doubling the storage when full.
extern "C" {
void* fn_80500264(unsigned bytes, unsigned* tag);
void fn_805005C4(void* storage);
}

struct ValueList {
    int* items;
    unsigned capacity;
    unsigned count;

    void SetCapacity(unsigned size)
    {
        if (size == capacity)
            return;
        int* fresh;
        if (size != 0) {
            fresh = Allocate(size);
            for (unsigned i = 0; i < count; i++)
                fresh[i] = items[i];
        } else {
            fresh = 0;
        }
        fn_805005C4(items);
        items = fresh;
        capacity = size;
    }

    static int* Allocate(unsigned size)
    {
        unsigned tag = 0;
        return (int*)fn_80500264(size * sizeof(int), &tag);
    }

    void Reserve(unsigned size)
    {
        if (size < count)
            size = count;
        SetCapacity(size);
    }
};

extern "C" unsigned PushBack(ValueList* list, const int& value)
{
    if (list->count == list->capacity)
        list->Reserve(list->capacity != 0 ? list->capacity * 2 : 1);
    list->items[list->count++] = value;
    return list->count - 1;
}
