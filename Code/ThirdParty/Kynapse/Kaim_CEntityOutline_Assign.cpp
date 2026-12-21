extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
void* fn_1_18DA00(void*);
void* fn_8000D334(void* block, void* (*ctor)(void*), void* (*dtor)(void*, int), int elemSize, int count);

struct KaimAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* Alloc(int size, void** out);
};

struct Vec3 {
    float x, y, z;
};

struct OutlineSlot {
    virtual void Copy(const OutlineSlot& other);
    unsigned char pad[0x10];
};

struct CEntityOutline {
    virtual void v0();
    virtual void v1();
    virtual unsigned int GetTypeID() const;
    Vec3* m_pts;
    OutlineSlot* m_slots;
    unsigned int m_slotCount;
    unsigned int m_count;
    unsigned int m_maxCount;
    float m_18, m_1c, m_20, m_24, m_28, m_2c;
};

CEntityOutline* fn_1_418728(CEntityOutline* self, const CEntityOutline* other) {
    unsigned int id1 = self->GetTypeID();
    unsigned int id2 = other->GetTypeID();
    if (id2 == id1) {
        self->m_count = other->m_count;
        if (self->m_maxCount != other->m_maxCount) {
            void* p = self->m_pts;
            if (p != 0) {
                if (p != 0) {
                    if (p != 0) {
                        lbl_1_data_45F60((char*)p - 0x10);
                    }
                }
            }
            unsigned int n = other->m_maxCount;
            self->m_maxCount = n;
            if (n != 0) {
                void* block = 0;
                int sz = (int)(n * 0xC + 0x10);
                void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(sz, &block);
                if (lbl_1_bss_4E1C0 != 0) {
                    lbl_1_bss_4E1C0(block, sz, res);
                }
                self->m_pts = (Vec3*)fn_8000D334(block, fn_1_18DA00, 0, 0xC, (int)n);
            } else {
                self->m_pts = 0;
            }
        }
        for (unsigned int i = 0; i < self->m_maxCount; i++) {
            self->m_pts[i] = other->m_pts[i];
        }
        unsigned int j = 0;
        do {
            self->m_slots[j].Copy(other->m_slots[j]);
            j++;
        } while (j < self->m_slotCount);
        self->m_18 = other->m_18;
        self->m_1c = other->m_1c;
        self->m_20 = other->m_20;
        self->m_24 = other->m_24;
        self->m_28 = other->m_28;
        self->m_2c = other->m_2c;
    }
    return self;
}
}
