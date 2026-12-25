// Compute the DJB2 hash (seed 0x1505) of a dereferenced key's string info and forward to Insert.

extern "C" {
struct KeyInfo {
    unsigned int lenAndFlags;
    unsigned int pad4;
    char data[1];
};

KeyInfo* GetInfo(void* key);
unsigned int HashBytes(const char* data, unsigned int len, unsigned int seed);
void Insert(void* a, void* b, void** keyPtr, unsigned int hash);

void HashAndInsert(void* a, void* b, void** keyPtr)
{
    void* key = *keyPtr;
    unsigned int len = GetInfo(key)->lenAndFlags & 0x7FFFFFFFu;
    unsigned int hash = HashBytes(GetInfo(key)->data, len, 0x1505u);
    Insert(a, b, keyPtr, hash);
}
}
