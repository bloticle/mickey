// Small helpers that install a dispatch table and connect an embedded member.
// The classes are unknown; offsets come from the retail functions.
#ifdef CONSTRUCT_WITH_ARGUMENT
struct Member { int data; };
struct Object {
    const void* dispatch;
    int unknown;
    Member member;
};

extern "C" {
extern const void* const ObjectDispatch[];
void ConstructMember(Member* member, void* const& argument);

void ConstructAt(Object* object, void* argument)
{
    if (object) {
        object->dispatch = ObjectDispatch;
        void* copy = argument;
        ConstructMember(&object->member, copy);
    }
}
}
#endif

#ifdef LINK_IF_ACTIVE
struct Link { int data[2]; };
struct Object {
    const void* dispatch;
    int unknown[2];
    Link link;
    void* owner;
};

extern "C" {
extern const void* const ObjectDispatch[];
void Connect(Link* link, void* target);

Object* ConstructLinked(Object* object, const void** active)
{
    object->dispatch = ObjectDispatch;
    if (*active)
        Connect(&object->link, object->owner);
    if (*active)
        Connect(&object->link, object);
    return object;
}
}
#endif

#ifdef DESTROY_ELEMENT
#include "Containers/RetainedPointer.h"
extern "C" void ReleaseElement(void*, RetainedPointer* element)
{
    if (element)
        element->Release();
}
#endif
