// Resizable buffer (elements of 4 bytes unless ELEMENT_WORDS says otherwise): grows by a quarter, shrinks below half capacity.
// The heap entry points and the owner argument are named from their use here; provisional.
#ifndef ELEMENT_WORDS
#define ELEMENT_WORDS 1
#endif

struct Element {
    void* words[ELEMENT_WORDS];
};

extern "C" {
struct Buffer {
    Element* data;
    unsigned size;
    unsigned capacity;
};

void Resize(Buffer* buffer, void* owner, unsigned size);
void DestroyElements(Element* first, unsigned count);
void SetCapacity(Buffer* buffer, void* owner, unsigned capacity);
void HeapFree(void* data);
void* HeapReallocate(void* data, unsigned bytes);
void* HeapAllocate(void* owner, unsigned bytes, const int* tag);

#ifdef RESIZE
void Resize(Buffer* buffer, void* owner, unsigned size)
{
    unsigned oldSize = buffer->size;
    if (size < oldSize) {
        DestroyElements(buffer->data + size, oldSize - size);
        if (size < buffer->capacity >> 1)
            SetCapacity(buffer, owner, size);
    } else if (size >= buffer->capacity) {
        SetCapacity(buffer, owner, size + (size >> 2));
    }
    buffer->size = size;
}
#endif

#ifdef SET_CAPACITY
void SetCapacity(Buffer* buffer, void* owner, unsigned capacity)
{
    if (capacity == 0) {
        if (buffer->data != 0) {
            HeapFree(buffer->data);
            buffer->data = 0;
        }
        buffer->capacity = 0;
    } else {
        unsigned rounded = (capacity + 3) & ~3;
        if (buffer->data != 0) {
            buffer->data = (Element*)HeapReallocate(buffer->data, rounded * sizeof(Element));
        } else {
            int tag = 2;
            buffer->data = (Element*)HeapAllocate(owner, rounded * sizeof(Element), &tag);
        }
        buffer->capacity = rounded;
    }
}
#endif

#ifdef RESIZE_AND_CONSTRUCT
void ConstructElements(Element* first, unsigned count);

void ResizeAndConstruct(Buffer* buffer, unsigned size)
{
    unsigned oldSize = buffer->size;
    Resize(buffer, buffer, size);
    if (size > oldSize)
        ConstructElements(buffer->data + oldSize, size - oldSize);
}
#endif

#ifdef APPEND
void Append(Buffer* buffer, const Element* value)
{
    Resize(buffer, buffer, buffer->size + 1);
    Element* slot = buffer->data + buffer->size - 1;
    if (slot != 0)
        *slot = *value;
}
#endif

#ifdef APPEND_CONSTRUCTED
void ConstructElement(Element* slot, const void* value);

void AppendConstructed(Buffer* buffer, const void* value)
{
    Resize(buffer, buffer, buffer->size + 1);
    Element* slot = buffer->data + buffer->size - 1;
    if (slot != 0)
        ConstructElement(slot, value);
}
#endif

#ifdef ASSIGN_ALL
void ResizeTo(Buffer* buffer, unsigned size);
void AssignElement(Element* to, const Element* from);

Buffer* AssignAll(Buffer* self, const Buffer* other)
{
    ResizeTo(self, other->size);
    for (unsigned i = 0; i < self->size; i++)
        AssignElement(&self->data[i], &other->data[i]);
    return self;
}
#endif

#ifdef PUSH
struct Stack {
    Element* top;
    int unknown4;
    Element* end;
};
struct Shared;
void GrowStack(Stack* stack);
void ConstructCopy(Element* slot, const void* value);

void Push(Stack* stack, Shared* const* value)
{
    if (++stack->top >= stack->end)
        GrowStack(stack);
    if (stack->top != 0)
        ConstructCopy(stack->top, PUSHED_VALUE);
}
#endif

#ifdef CHUNKED_APPEND
struct ChunkedBuffer {
    unsigned size;
    unsigned chunkCount;
    unsigned unknown8;
    Element** chunks;
};
void AddChunk(ChunkedBuffer* self, unsigned chunk);

Element* GetEnd(ChunkedBuffer* self)
{
    unsigned chunk = self->size >> 10;
    if (chunk >= self->chunkCount)
        AddChunk(self, chunk);
    return &self->chunks[chunk][self->size & 0x3ff];
}
#endif
}
