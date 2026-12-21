extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
void* fn_1_1919EC(void*);
void* fn_8000D334(void* block, void* (*ctor)(void*), void (*dtor)(void*, int), int elemSize, int count);
void* memcpy(void* dst, const void* src, unsigned int n);

struct KaimAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* Alloc(int size, void** out);
};

struct OutlineSlot {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned int GetCapacity();
    void* m_key;
    void* m_buf;
    unsigned int m_count;
    unsigned char m_flag;
};

void fn_1_4181A0(OutlineSlot* self, void* key) {
    self->m_count = self->GetCapacity();
    void* p = self->m_buf;
    if (p != 0) {
        if (p != 0) {
            if (p != 0) {
                lbl_1_data_45F60((char*)p - 0x10);
            }
        }
    }
    unsigned int n = self->m_count;
    if (n != 0) {
        void* block = 0;
        int sz = (int)(n * 8 + 0x10);
        void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(sz, &block);
        if (lbl_1_bss_4E1C0 != 0) {
            lbl_1_bss_4E1C0(block, sz, res);
        }
        self->m_buf = fn_8000D334(block, fn_1_1919EC, 0, 8, (int)n);
    }
    self->m_key = key;
}
}
