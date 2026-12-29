// Gamebryo NiObject::CreateClone pattern (allocate, construct, CopyMembers).
struct NiMemHint {
    unsigned int raw;
};

extern "C" {
void* NiNewObject(unsigned int size, const NiMemHint* hint);
void* Ctor(void*);
void CopyMembers(const void* self, void* dest, void* cloningProcess);

void* Entry(const void* self, void* cloningProcess) {
    NiMemHint hint = {0};
    void* mem = NiNewObject(OBJ_SIZE, &hint);
    if (mem) {
        mem = Ctor(mem);
    }
    CopyMembers(self, mem, cloningProcess);
    return mem;
}
}
