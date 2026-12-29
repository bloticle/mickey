// MouseTrap pooled object Preallocate(int targetCount) pattern (REL, 340 B).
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

#define ARRAY_ELEMENT PoolItem*
#include "Containers/GrowableArray.h"

struct ItemPool : GrowableArray<PoolItem*> {
    void* owner;
};

extern "C" {
void* NiNewObject(unsigned int size, const NiMemHint* hint);
PoolItem* ItemCtor(void* mem);

void Entry(ItemPool* pool, int target) {
    int oldCount = pool->size;
    if (oldCount < target) {
        pool->Reserve(target);
        pool->size = (unsigned short)target;
        if (oldCount < target) {
            for (int i = oldCount; i < target; ++i) {
                NiMemHint hint = {0};
                void* mem = NiNewObject(OBJ_SIZE, &hint);
                if (mem) {
                    mem = ItemCtor(mem);
                }
                pool->data[(unsigned short)i] = static_cast<PoolItem*>(mem);
                pool->data[(unsigned short)i]->Init(pool->owner);
            }
        }
    }
}
}
