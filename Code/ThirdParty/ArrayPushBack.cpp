// Append one pointer-sized element to a growable array by resizing it first and then
// copy-constructing the value in the new last slot.
struct Element {
    void* value;
};

struct Array {
    Element* data;
    unsigned size;
    unsigned capacity;
};

extern "C" {
void ResizeUninitialized(Array* array, const void* heapAddress, unsigned size);
void CopyConstruct(Element* target, const Element* source);

void PushBack(Array* array, const Element* value)
{
    ResizeUninitialized(array, array, array->size + 1);
    Element* last = array->data + array->size - 1;
    if (last)
        CopyConstruct(last, value);
}
}
