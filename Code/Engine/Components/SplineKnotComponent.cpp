#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"
#include "Entities/EntityLookup.h"

typedef __vec2x32float__ Pair;
struct Point {
    Pair xy, zw;
    void Copy(const Point& other) {
        xy = other.xy;
        zw = other.zw;
    }
} __attribute__((aligned(16)));

struct SplineKnotComponent : ComponentProperties {
    char unknown2C[0x28];
    char nextStop[8];
    char branchPath[8];
    char unknown64[0x40];
    float* distances;
    unsigned short distanceCount;
    char unknownAA[0xA];
    Point* mainPath;
    unsigned short mainCount;
    unsigned short mainCapacity;
    Point* branchPathPoints;
    unsigned short branchCount;
    unsigned short branchCapacity;
    float length;
    float branchLength;
    JPSGeneralEntity* previous;
    bool previousCached;
};

struct SegmentNodes {
    JPSGeneralEntity* start;
    JPSGeneralEntity* end;
};
struct KnotEntityBase : Unresolved<0x0C, 0x100, EntityBase> {};
struct KnotEntity : Unresolved<0x100, 0x1F8, KnotEntityBase> {
    virtual bool RequiresValidation() = 0;
};

extern "C" {
JPSGeneralEntity* const& GetNextStopEntity(SplineKnotComponent*);
JPSGeneralEntity* const& GetBranchPathEntity(SplineKnotComponent*);
bool FindPrevSplineSegment(SplineKnotComponent*, SegmentNodes&);
SplineKnotComponent* GetKnot(EntityView*);
void StoreEntity(void*, JPSGeneralEntity* const&);

#ifdef RANGE_KnotLookup
Handle NextKnot(SplineKnotComponent* self) {
    return HandleFor(GetNextStopEntity(self));
}

EntityView* GetPreviousKnotEntity(SplineKnotComponent* self) {
    if (!self->previousCached) {
        SegmentNodes nodes;
        FindPrevSplineSegment(self, nodes);
    }
    return self->previous;
}
#endif

#ifdef RANGE_KnotFind
bool FindSplineSegment(SplineKnotComponent* self, SegmentNodes& nodes, bool branch) {
    nodes.start = 0;
    nodes.end = 0;
    nodes.start = self->owner;
    JPSGeneralEntity* main = GetNextStopEntity(self);
    JPSGeneralEntity* alternate = GetBranchPathEntity(self);
    if (branch) nodes.end = alternate;
    else nodes.end = main;
    if (!nodes.end) return false;
    return true;
}
#endif

#ifdef RANGE_KnotSetNext
void SetNextStopEntity(SplineKnotComponent* self, JPSGeneralEntity* const& target) {
    if (target && reinterpret_cast<KnotEntity*>(target)->RequiresValidation() && !GetKnot(target))
        StoreEntity(self->nextStop, 0);
    else
        StoreEntity(self->nextStop, target);
}
#endif

#ifdef RANGE_KnotSetBranch
void SetBranchPathEntity(SplineKnotComponent* self, JPSGeneralEntity* const& target) {
    if (target && reinterpret_cast<KnotEntity*>(target)->RequiresValidation() && !GetKnot(target))
        StoreEntity(self->branchPath, 0);
    else
        StoreEntity(self->branchPath, target);
}
#endif

#ifdef RANGE_KnotCount
int GetNumberSubSegments(SplineKnotComponent* self, bool branch) {
    return (branch ? self->branchCount : self->mainCount) + 1;
}
#endif

#ifdef RANGE_KnotPrevious
struct KnotEntry {
    Handle entity;
    KnotEntry* next;
};
struct KnotList {
    KnotEntry* first;
    KnotEntry* last;
};
struct KnotIterator {
    KnotList* list;
    KnotEntry* current;
};
void CollectKnots(World*, KnotList&);
void NextEntry(KnotIterator*);
struct NodeAllocator { unsigned char tag; } __attribute__((aligned(4)));
void ReleaseEntry(NodeAllocator*, KnotEntry*);

inline void ClearEntries(KnotList& list) {
    KnotEntry* entry = list.first;
    while (entry) {
        KnotEntry* next = entry->next;
        NodeAllocator allocator;
        allocator.tag = 0;
        ReleaseEntry(&allocator, entry);
        entry = next;
    }
    list.first = 0;
    list.last = 0;
}

bool FindPrevSplineSegment(SplineKnotComponent* self, SegmentNodes& nodes) {
    nodes.start = 0;
    nodes.end = self->owner;
    if (self->previousCached) {
        if (self->previous) {
            nodes.start = self->previous;
            return true;
        }
        return false;
    }
    self->previousCached = true;
    KnotList knots = {0, 0};
    CollectKnots(world, knots);
    KnotIterator it = {&knots, knots.first};
    for (; it.current; NextEntry(&it)) {
        JPSGeneralEntity* entity = static_cast<JPSGeneralEntity*>(ResolveEntity(it.current->entity));
        if (!entity) continue;
        SplineKnotComponent* knot = GetKnot(entity);
        if (!knot) continue;
        JPSGeneralEntity* next = GetNextStopEntity(knot);
        JPSGeneralEntity* branch = GetBranchPathEntity(knot);
        if (next == nodes.end) {
            nodes.start = entity;
            self->previous = entity;
            ClearEntries(knots);
            return true;
        }
        if (branch == nodes.end) {
            nodes.start = entity;
            self->previous = entity;
            ClearEntries(knots);
            return true;
        }
    }
    ClearEntries(knots);
    return false;
}
#endif

struct Visited {
    JPSGeneralEntity** data;
    unsigned short size, capacity;

    int Find(JPSGeneralEntity* entity) const {
        for (unsigned short i = 0; i < size; ++i)
            if (data[i] == entity)
                return i;
        return -1;
    }
};
struct KnotAllocator { unsigned state; };
void InsertEntity(Visited*, unsigned short, JPSGeneralEntity* const&);
void FreeArray(KnotAllocator*, JPSGeneralEntity**);

#ifdef RANGE_TerminalKnot
Handle TerminalKnot(SplineKnotComponent* self, bool branch) {
    JPSGeneralEntity* current = self->owner;
    JPSGeneralEntity* next = 0;
    next = branch ? GetBranchPathEntity(self) : GetNextStopEntity(self);
    Visited visited;
    visited.data = 0;
    visited.size = 0;
    visited.capacity = 0;
    InsertEntity(&visited,0,current);
    InsertEntity(&visited,visited.size,next);
    while (next) {
        current = next;
        SplineKnotComponent* knot = GetKnot(current);
        next = branch ? GetBranchPathEntity(knot) : GetNextStopEntity(knot);
        if (visited.Find(next) != -1)
            break;
        InsertEntity(&visited,visited.size,next);
    }
    Handle result = HandleFor(current);
    if (visited.data) {
        KnotAllocator allocator;
        visited.size = 0;
        FreeArray(&allocator,visited.data);
        visited.data = 0;
    }
    visited.capacity = 0;
    return result;
}
#endif

void GetPosition(EntityView*, Point*);
#ifdef RANGE_SegmentEndpoints
void SegmentEndpoints(SplineKnotComponent* self, int i, Point* start, Point* end, bool branch) {
    if (!i)
        GetPosition(self->owner,start);
    else
        start->Copy(branch ? self->branchPathPoints[(unsigned short)(i - 1)] : self->mainPath[(unsigned short)(i - 1)]);
    if (i == (branch ? self->branchCount : self->mainCount))
        GetPosition(branch ? GetBranchPathEntity(self) : GetNextStopEntity(self),end);
    else
        end->Copy(branch ? self->branchPathPoints[(unsigned short)i] : self->mainPath[(unsigned short)i]);
}
#endif

}
