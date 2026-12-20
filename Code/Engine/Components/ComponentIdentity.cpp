// Internal component identifier. The first level uses index zero.
// Additional levels advance the index even after the fixed buffer is full.
struct ComponentPath {
    ComponentPath() {}
    // A nontrivial copy constructor selects caller-provided result storage.
    ComponentPath(const ComponentPath&);
    ComponentPath(const ComponentPath& parent, unsigned char value);
    unsigned level;
    unsigned char parts[4];
};

#ifdef COMPONENT_PATH_RUNTIME
extern "C" {
void* memset(void*, int, unsigned long);
void* memcpy(void*, const void*, unsigned long);

__declspec(noinline) ComponentPath* ResetPath(ComponentPath* path) {
    path->level = ~0u;
    memset(path->parts, 0, sizeof(path->parts));
    return path;
}
}

ComponentPath::ComponentPath(const ComponentPath& parent, unsigned char value) {
    level = parent.level + 1;
    memcpy(parts, parent.parts, sizeof(parts));
    if (level < sizeof(parts))
        parts[level] = value;
}

extern "C" {
__declspec(noinline) ComponentPath* BasePath(ComponentPath* out) {
    return ResetPath(out);
}

ComponentPath* RootPath(ComponentPath* out, const void*) {
    return BasePath(out);
}
}
#else
#include "Name.h"

#include "Components/ComponentLookup.h"

extern "C" {
ComponentPath* RootPath(ComponentPath*, const void*);

#if defined(COMPONENT_VIEW) || defined(COMPONENT_LOOKUP)
__declspec(noinline) void* LookupComponent(EntityComponents*);
#endif

#ifdef COMPONENT_VIEW
void* FromInterface(EntityView* view) {
    if (!view)
        return 0;
    return LookupComponent(static_cast<EntityComponents*>(view));
}
#endif

#ifdef COMPONENT_LOOKUP
extern unsigned char typeId;
void* LookupComponent(EntityComponents* entity) {
    return entity->GetComponentByType<INTERFACE_OFFSET>(typeId);
}
#endif

#ifdef COMPONENT_NAME
extern Name registeredName;
void CopyName(Name* out) {
    RetainName(&registeredName);
    out->text = registeredName.text;
}
#endif

#ifdef COMPONENT_LEVEL
ComponentPath GetPath(const char* self) {
    ComponentPath parent;
    RootPath(&parent, self + INTERFACE_OFFSET);
    return ComponentPath(parent, LEVEL_VALUE);
}
#endif
}
#endif
