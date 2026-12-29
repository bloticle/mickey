// MouseTrap pooled object Acquire() pattern (REL, 200 B).
struct NiMemHint {
    unsigned int raw;
};

struct PoolItemPad {
    int pad;
};

struct PoolItem : PoolItemPad {
    virtual void Pad00() = 0; virtual void Pad04() = 0; virtual void Pad08() = 0; virtual void Pad0C() = 0;
    virtual void Pad10() = 0; virtual void Pad14() = 0; virtual void Pad18() = 0; virtual void Pad1C() = 0;
    virtual void Pad20() = 0; virtual void Pad24() = 0; virtual void Pad28() = 0; virtual void Pad2C() = 0;
    virtual void Pad30() = 0;
    virtual void Init(void* owner) = 0; // +0x3C
};

struct ItemPool {
    PoolItem** items;
    unsigned short count;
    unsigned short cap;
    void* owner;
};

extern "C" {
int IsInUse(PoolItem* item);
void* NiNewObject(unsigned int size, const NiMemHint* hint);
PoolItem* ItemCtor(void* mem);
void InsertItem(ItemPool* pool, unsigned int idx, PoolItem* const& item);

PoolItem* Entry(ItemPool* pool) {
    int i = 0;
    int n = pool->count;
    for (; i < n; ++i) {
        if (!IsInUse(pool->items[(unsigned short)i])) {
            return pool->items[(unsigned short)i];
        }
    }
    PoolItem* item;
    NiMemHint hint;
    hint.raw = 0;
    void* mem = NiNewObject(OBJ_SIZE, &hint);
    if (mem) {
        mem = ItemCtor(mem);
    }
    item = static_cast<PoolItem*>(mem);
    item->Init(pool->owner);
    InsertItem(pool, pool->count, item);
    return item;
}
}
