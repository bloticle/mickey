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
struct EntityComponents {
    char unknown00[0x18];
    char** components;
    char unknown1C[12];
    char lookup[0x1C];
    unsigned char* indices;
};
struct Name { const char* text; };

extern "C" {
void* GetLookup(void*);
unsigned char FindTypeIndex(void*, unsigned char);
void Retain(const Name&);
ComponentPath* RootPath(ComponentPath*, const void*);

#ifdef COMPONENT_LOOKUP
extern unsigned char typeId;
void* LookupComponent(EntityComponents* entity) {
    unsigned char type = typeId;
    unsigned char index = entity->indices
        ? entity->indices[type]
        : FindTypeIndex(GetLookup(entity->lookup), type);
    if (index == 0xFF)
        return 0;
    char* component = entity->components[index];
    if (component)
        component -= INTERFACE_OFFSET;
    return component;
}
#endif

#ifdef COMPONENT_NAME
extern Name registeredName;
void CopyName(Name* out) {
    Retain(registeredName);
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
