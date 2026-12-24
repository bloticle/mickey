// Release the storage of an array with 16-bit counts, either as a method or as
// part of its destructor. The storage goes back through an empty allocator object.
typedef unsigned short Index;

struct Allocator {};

extern "C" {
void FreeStorage(const Allocator& allocator, void* data);
void ReleaseObject(void* object);

struct Buffer {
    void* data;
    Index count;
    Index capacity;

    void Release() {
        if (data) {
            count = 0;
            FreeStorage(Allocator(), data);
            data = 0;
        }
        capacity = 0;
    }
};

#ifdef DESTRUCTOR
void* DestroyBuffer(Buffer* buffer, int mode)
{
    if (buffer) {
        buffer->Release();
        if (mode > 0)
            ReleaseObject(buffer);
    }
    return buffer;
}
#endif

#ifdef RELEASE
void ReleaseBuffer(Buffer* buffer)
{
    buffer->Release();
}
#endif
}
