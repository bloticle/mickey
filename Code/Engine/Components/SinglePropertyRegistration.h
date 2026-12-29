#pragma once
#include "Name.h"

struct Descriptor {
    const void* dispatch;
    Name fields[4];
    bool externalAsset;
};
union ComponentId { struct { unsigned char a, b, c, d; }; unsigned value; };

extern "C" {
bool Register(void*);
void CopyName(Name*, const Name*);
struct Tag { unsigned id; Tag() : id(0) {} };
void* NiNewObject(unsigned, const Tag&);

inline void SetName(Name& name, const char* text) {
    if (name.text != text) {
        Name previous = name;
        name.text = Intern(text);
        ReleaseName(&previous);
    }
}

extern const Name propertyType;
extern const char descriptorTable[];
void InitDescriptor(Descriptor*);
}

// Keep the names at their call sites so CodeWarrior loads them from the correct pool.
#define REGISTER_SINGLE_PROPERTY(Type, entry, displayName, componentName, byte0, byte1, byte2, byte3, size, field) do { \
    Type& r = entry; \
    Descriptor* descriptor; \
    r.active = Register(r.token); \
    SetName(r.display, displayName); \
    SetName(r.component, componentName); \
    ComponentId id; \
    id.a = byte0; \
    id.b = byte1; \
    id.c = byte2; \
    id.d = byte3; \
    r.id.value = id.value; \
    Tag tag; \
    descriptor = static_cast<Descriptor*>(NiNewObject(size, tag)); \
    if (descriptor) { \
        InitDescriptor(descriptor); \
        descriptor->dispatch = descriptorTable; \
    } \
    r.descriptor = descriptor; \
    Name name = {Intern(field)}; \
    Name display = {Intern(0)}; \
    Name semantic = {Intern(0)}; \
    Descriptor* property = r.descriptor; \
    CopyName(&property->fields[0], &name); \
    CopyName(&property->fields[1], &display); \
    CopyName(&property->fields[2], &propertyType); \
    CopyName(&property->fields[3], &semantic); \
    property->externalAsset = false; \
    ReleaseName(&semantic); \
    ReleaseName(&display); \
    ReleaseName(&name); \
    r.first = r.descriptor; \
} while (0)
