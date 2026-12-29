namespace {
struct Point { float x, y, z; };
struct Node;
struct Path;
struct Visitor {
    virtual void Unknown08() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown1C() = 0;
    virtual unsigned char Visit(void*, Path*, Node*, void*, Node*) = 0;
};
struct VisitContext { Visitor* visitor; void* data; void* owner; };

struct SearchState {
    char unknown00[0x10];
    Point start;
    float elapsed, cost, distance;
    Point current, previous;
    float remaining;
};
}

extern "C" {
extern const float zero, invalid;

#ifdef RANGE_VisitPath
bool VisitPath(Path* self, Node* a, Node* b, VisitContext* context) {
    return context->visitor->Visit(context->owner, self, a, context->data, b) != 0;
}
#endif

#ifdef RANGE_ResetSearch
void ResetSearch(SearchState* self) {
    self->cost = zero;
    self->distance = zero;
    self->start.x = self->start.y = self->start.z = invalid;
    self->previous.x = invalid;
    self->previous.y = invalid;
    self->previous.z = invalid;
    self->current.x = invalid;
    self->current.y = invalid;
    self->current.z = invalid;
    self->remaining = zero;
    self->elapsed = zero;
}
#endif

}
