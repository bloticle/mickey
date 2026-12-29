// Havok named-slot lookup + virtual dispatch pattern (DOL, 228 B, -use_lmw_stmw on).
struct Target {
    virtual void Pad00() = 0; virtual void Pad04() = 0; virtual void Pad08() = 0; virtual void Pad0C() = 0;
    virtual void Pad10() = 0; virtual void Pad14() = 0; virtual void Pad18() = 0; virtual void Pad1C() = 0;
    virtual void Dispatch0(void* arg) = 0; // +0x28
    virtual void Dispatch1(void* arg) = 0; // +0x2C
    virtual void Dispatch2(void* arg) = 0; // +0x30
    virtual void Dispatch3(void* arg) = 0; // +0x34
    virtual void Dispatch4(void* arg) = 0; // +0x38
    virtual void Dispatch5(void* arg) = 0; // +0x3C
    virtual void Dispatch6(void* arg) = 0; // +0x40
    virtual void Dispatch7(void* arg) = 0; // +0x44
    virtual void Dispatch8(void* arg) = 0; // +0x48
    virtual void Dispatch9(void* arg) = 0; // +0x4C
    virtual void Dispatch10(void* arg) = 0; // +0x50
    virtual void Dispatch11(void* arg) = 0; // +0x54
    virtual void Dispatch12(void* arg) = 0; // +0x58
    virtual void Dispatch13(void* arg) = 0; // +0x5C
    virtual void Dispatch14(void* arg) = 0; // +0x60
};

struct SlotPair {
    void* key;
    Target* target;
};

struct StringMapHost {
    char pad[0x4C];
    int mapField;
};

struct Inner1 {
    char pad[8];
    StringMapHost* mapHost;
};

struct Inner0 {
    char pad[0xC];
    Inner1* inner1;
};

struct SubObj {
    char pad0[0xC];
    SlotPair* pairs;
    int count;
    char pad14[4];
    Inner0* inner0;
};

struct Host {
    char pad0[0xC];
    SubObj* sub;
    void* arg;
};

extern "C" {
void* MapGet(void* map, const char* name, void* defVal);
void* StrDup(const char* name);
void MapInsert(void* map, void* key, void* val);

static inline int FindSlot(const SubObj* sub, void* key) {
    for (int i = 0; i < sub->count; ++i) {
        if (sub->pairs[i].key == key) {
            return i;
        }
    }
    return -1;
}

void Entry(Host* self, const char* name) {
    SubObj* sub = self->sub;
    StringMapHost* mh = sub->inner0->inner1->mapHost;
    void* key;
    if (name) {
        key = MapGet(&mh->mapField, name, 0);
        if (!key) {
            key = StrDup(name);
            MapInsert(&mh->mapField, key, key);
        }
    } else {
        key = 0;
    }
    int idx = FindSlot(sub, key);
    self->sub->pairs[idx].target->DISPATCH_FN(self->arg);
}
}
