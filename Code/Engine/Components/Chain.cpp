#include "Entities/ActorView.h"
#include "Entities/EntityLookup.h"
#include "ReferenceCount.h"

struct ChainTarget : ReferenceCounted { unsigned references; };
struct ChainLink {
    Handle source;
    float age;
    bool pending, flag;
    PropertyTriple position;
    char unknown18[8];
    ChainLink* next;
    ChainLink* previous;
    int index;
    ChainTarget* first;
    ChainTarget* second;
    char unknown34[0x1C];
};
struct ChainParams {
    bool flag;
    float interval;
    bool flag2;
    int type;
    float minimum, maximum;
};
struct Chain {
    ChainParams params;
    ChainLink* first;
    ChainLink* last;
    bool dead;
};
typedef unsigned short Index;

struct Tag {
    unsigned id;
    Tag() : id(0) {}
};
struct Allocator { unsigned char state; Allocator() : state(0) {} };
extern "C" Chain* Resize(const Allocator&, Chain*, unsigned, unsigned, const Tag&);
extern "C" Chain* Allocate(const Allocator&, unsigned, const Tag&);

struct Chains {
    Chain& operator[](Index i) const { return data[i]; }
    Chain* data;
    Index count;
    Index capacity;

    static int Growth(Index capacity, Index requested) {
        // Stop doubling once the next capacity would overflow an Index.
        if (capacity > 0x7FFF)
            return 0xFFFF - capacity;
        return requested > Index(capacity * 2) ? requested - capacity : capacity;
    }

    void Grow(Index extra) {
        Index next = capacity + extra;
        if (data)
            data = Resize(Allocator(), data, count, next, Tag());
        else
            data = Allocate(Allocator(), next * sizeof(Chain), Tag());
        capacity = next;
    }

    void Reserve(int requested) {
        Index current = capacity;
        if (requested > current) {
            int extra = Growth(current, requested);
            if (extra > 0)
                Grow(extra);
        }
    }

    void SetCount(int requested) {
        Reserve(requested);
        Index size = requested;
        if (size < count) {
            for (Index i = size; i < count; ++i) data[i].~Chain();
        }
        count = size;
    }
};

extern "C" {
void NiDeleteObject(void*,unsigned);
ChainLink* CreateLink(Chains*,int,const Handle&);

inline void ReleaseTarget(ChainTarget** slot) {
    if (slot) {
        ChainTarget* target = *slot;
        if (target && !DecrementReference(target->references))
            target->DeleteThis();
    }
}

#ifdef RANGE_ClearChains
void ClearChains(Chains* self) {
    for (int i = 0; i < self->count; ++i) {
        ChainLink* link = (*self)[i].first;
        while (link) {
            ChainLink* next = link->next;
            if (link) {
                ReleaseTarget(&link->second);
                ReleaseTarget(&link->first);
                NiDeleteObject(link,sizeof(ChainLink));
            }
            link = next;
        }
        (*self)[i].first = 0;
        (*self)[i].last = 0;
    }
}
#endif

#ifdef RANGE_ResizeChains
void ResizeChains(Chains* self, int count) {
    self->SetCount(count);
}
#endif

#ifdef RANGE_AppendLink
void AppendLink(Chains* self, int i, const Handle& source) {
    ChainLink* link = CreateLink(self,i,source);
    link->next = 0;
    link->previous = (*self)[i].last;
    (*self)[i].last->next = link;
    (*self)[i].last = link;
}
#endif

#ifdef RANGE_EndChain
void EndChain(Chains* self, int i) {
    (*self)[i].dead = true;
}
#endif
}
