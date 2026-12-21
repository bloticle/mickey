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

OutlineSlot* fn_1_4182B8(OutlineSlot* self, const OutlineSlot* other) {
    if (self->m_count != other->m_count) {
        if (self->m_buf != 0) {
            lbl_1_data_45F60(self->m_buf);
        }
        unsigned int n = other->m_count;
        self->m_count = n;
        void* res_buf;
        if (n != 0) {
            void* block = 0;
            int sz = (int)(n * 8 + 0x10);
            void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(sz, &block);
            if (lbl_1_bss_4E1C0 != 0) {
                lbl_1_bss_4E1C0(block, sz, res);
            }
            res_buf = fn_8000D334(block, fn_1_1919EC, 0, 8, (int)n);
        } else {
            res_buf = 0;
        }
        self->m_buf = res_buf;
    }
    memcpy(self->m_buf, other->m_buf, self->m_count * 8);
    self->m_flag = other->m_flag;
    return self;
}
}
