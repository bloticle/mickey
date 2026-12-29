// Havok hkArrayBase::_clearAndDeallocate(hkMemoryAllocator&, int elemSize) pattern (116 B).
struct HkMemRouter {
    virtual void Pad00() = 0; // +0x08
    virtual void Pad04() = 0; // +0x0C
    virtual void Pad08() = 0; // +0x10
    virtual void Pad0C() = 0; // +0x14
    virtual void BufFree(void* ptr, int count, int elemSize) = 0; // +0x18
};

struct HkMemInstance {
    char pad[0x10];
    HkMemRouter* router;
};

struct HkArrayBase {
    void* data;
    int size;
    int capAndFlags;

    int Capacity() const { return capAndFlags & 0x3FFFFFFF; }
};

extern "C" {
HkMemInstance* HkGetMemory();

void Entry(HkArrayBase* self) {
#ifdef DOUBLE_NULL_CHECK
    if (self) {
        if (self) {
#endif
    HkMemRouter* a = HkGetMemory()->router;
    self->size = 0;
    if ((self->capAndFlags & 0x80000000) == 0) {
        a->BufFree(self->data, self->Capacity(), ELEM_SIZE);
    }
    self->data = 0;
    self->capAndFlags = 0x80000000;
#ifdef DOUBLE_NULL_CHECK
        }
    }
#endif
}
}
