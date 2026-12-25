// Iterate arr->count pointer entries in arr->data and invoke Action(self, entry).

extern "C" {
struct PtrVec {
    void** data;
    unsigned int count;
};

void ActionFn(void* self, void* entry);

void ForEachPtrVec(void* self, const PtrVec* arr)
{
    unsigned int i = 0;
    unsigned int count = arr->count;
    while (i < count) {
        ActionFn(self, arr->data[i]);
        ++i;
    }
}
}
