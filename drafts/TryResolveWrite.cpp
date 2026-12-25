// Look up an object, resolve it with a zero tag and argument, and write to out.

extern "C" {
void* Lookup(void* a, void* b);
void* Resolve(const unsigned char* tag, void* obj, void* zero);
void Write(const unsigned char* tag, void* obj, void* out);

int TryResolveWrite(void* a, void* b, void* out)
{
    void* obj = Lookup(a, b);
    if (obj != 0) {
        unsigned char tag1 = 0;
        obj = Resolve(&tag1, obj, 0);
        if (obj != 0) {
            unsigned char tag2 = 0;
            Write(&tag2, obj, out);
            return 1;
        }
    }
    return 0;
}
}
