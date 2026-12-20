#ifdef RANGE_CollisionData
#include "EntityCollision.h"

extern "C" {
__declspec(noinline) FilterInfo* GetFilter(CollisionBody*);

FilterInfo* GetStoredFilter(Collider* collider) {
    return collider ? GetFilter(collider->GetBody(0)) : 0;
}

__declspec(noinline) FilterInfo* GetFilter(CollisionBody* body) {
    return body ? body->userData : 0;
}

const FilterInfo* GetConstFilter(const CollisionBody* body) {
    return body ? body->userData : 0;
}
}
#else
#include "EntityCollision.h"

extern "C" {
Collider* GetCollider(EntityView*);

extern unsigned nextGroup;
extern const unsigned defaultIgnore;
FilterInfo* GetStoredFilter(Collider*);

__declspec(noinline) int ReadFilter(EntityView* entity, unsigned& group,
                                   unsigned& index, unsigned& ignore) {
    Collider* collider = GetCollider(entity);
    if (!collider || !collider->GetBody(0))
        return 0;

    unsigned bits = collider->GetBody(0)->filter;
    group = bits >> 17;
    index = (bits >> 5) & 31;
    ignore = (bits >> 10) & 31;
    return 1;
}

__declspec(noinline) int WriteFilter(EntityView* entity, const unsigned& group,
                                    const unsigned& index, const unsigned& ignore) {
    Collider* collider = GetCollider(entity);
    if (!collider || !collider->GetBody(0))
        return 0;

    FilterInfo* saved = GetStoredFilter(collider);
    if (saved) {
        saved->group = group;
        saved->index = index;
    }
    collider->SetFilter(group, index, ignore);
    return 1;
}

void FilterCollision(EntityView* self,EntityView* other,unsigned index) {
    unsigned group=0, current=0, ignore=0;
    if (!ReadFilter(self,group,current,ignore))
        return;
    Collider* collider=GetCollider(other);
    if (!collider || !collider->GetBody(0))
        return;
    // Apply the original group to the peer, even when allocating a new one.
    if (!group) {
        unsigned fresh = ++nextGroup;
        unsigned base = 6;
        WriteFilter(self, fresh, base, defaultIgnore);
    }
    collider->SetFilter(group,index,current);
}
extern const unsigned defaultIgnore2;
void FilterSameIndex(EntityView* self,EntityView* other) {
    unsigned group=0, current=0, ignore=0;
    if (!ReadFilter(self,group,current,ignore))
        return;
    Collider* collider=GetCollider(other);
    if (!collider || !collider->GetBody(0))
        return;
    // Apply the original group to the peer, even when allocating a new one.
    if (!group) {
        unsigned fresh = ++nextGroup;
        unsigned base = 6;
        WriteFilter(self, fresh, base, defaultIgnore2);
    }
    collider->SetFilter(group,current,current);
}
FilterInfo* GetFilter(void*);
void RestoreCollision(EntityView* entity) {
    Collider* collider = GetCollider(entity);
    if (!collider || !collider->GetBody(0))
        return;
    unsigned group = 0, index = 0;
    FilterInfo* info = GetFilter(collider->GetBody(0));
    if (info) {
        group = info->group;
        index = info->index;
    }
    collider->SetFilter(group,index,0);
}
}
#endif
