// Allocate a 12-byte object via NiNewObject, construct it, call Init8(obj+8, 0), return obj.

extern "C" {
int* GetTag(int* out, int zero);
void* NiNewObject(unsigned int size, int* tag);
char* CtorObj(void* obj);
void Init8(void* sub, int zero);

char* CreateAndInitObjC()
{
    int tmp;
    int tag = *GetTag(&tmp, 0);
    void* raw = NiNewObject(0xC, &tag);
    char* obj = static_cast<char*>(raw);
    if (obj != 0) {
        obj = CtorObj(obj);
    }
    Init8(obj + 8, 0);
    return obj;
}
}
