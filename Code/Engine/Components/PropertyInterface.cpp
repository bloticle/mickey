#include "Components/ComponentProperties.h"

#include "Components/PropertyInterface.h"

extern "C" {
int AssignInterfaceID(unsigned*);

#ifdef InterfaceID
extern unsigned lastInterfaceID;

int AssignInterfaceID(unsigned* id) {
    *id = lastInterfaceID + 1;
    lastInterfaceID = *id;
    return 1;
}
#endif

InterfaceStorage* DestroyInterface(InterfaceStorage*, int);
#ifdef InterfaceCleanup
void ReleaseInterfaceName(Name*);
void DeleteInterface(void*);

InterfaceStorage* DestroyInterface(InterfaceStorage* self, int mode) {
    if (self) {
        if (&self->name)
            ReleaseInterfaceName(&self->name);
        if (mode > 0)
            DeleteInterface(self);
    }
    return self;
}
#endif

void Hook128();
void Hook12C();
void Hook130();
int Hook134();
void Hook138();
void Hook13C();
void Hook140();
void Hook144();

#ifdef InterfaceHooks
int DefaultHook();
void Hook128() {}
void Hook12C() {}
void Hook130() {}
int Hook134() { return DefaultHook(); }
void Hook138() {}
void Hook13C() {}
void Hook140() {}
void Hook144() {}
#endif

#ifdef InterfaceDefaults
typedef void (*Method)();
extern Method interfaceTable[];
void* memset(void*, int, unsigned);

InterfaceStorage* InitSecondary(InterfaceStorage* self) {
    self->dispatch = interfaceTable;
    memset(&self->id, 0, sizeof(self->id));
    AssignInterfaceID(&self->id);
    self->name.text = emptyName;
    return self;
}

// The base class rejects property operations without changing the destination.
int IsAnimated(const InterfaceStorage*) { return 0; }
int SupportsAddition(const InterfaceStorage*) { return 0; }
int AddProperty(InterfaceStorage*) { return 0; }
int MakeCollection(InterfaceStorage*) { return 0; }
int RemoveProperty(InterfaceStorage*) { return 0; }

#define READ_DEFAULT(key, type) \
    int Read##key(const InterfaceStorage*, const Name*, type*, unsigned) { return 0; }
#define WRITE_DEFAULT(key, type) \
    int Write##key(InterfaceStorage*, const Name*, type, unsigned) { return 0; }

READ_DEFAULT(Float, float)
READ_DEFAULT(Bool, PropertyByte)
READ_DEFAULT(Int, int)
READ_DEFAULT(Unsigned, unsigned)
READ_DEFAULT(Short, short)
READ_DEFAULT(UShort, PropertyUShort)
READ_DEFAULT(Name, Name)
READ_DEFAULT(Point2, PropertyPair)
READ_DEFAULT(Point3, PropertyTriple)
READ_DEFAULT(Rotation, PropertyQuad)
READ_DEFAULT(Matrix, PropertyMatrix)
READ_DEFAULT(Color, PropertyTriple)
READ_DEFAULT(ColorA, PropertyQuad)
READ_DEFAULT(Object, unsigned)
READ_DEFAULT(Entity, EntityView*)
READ_DEFAULT(Pointer, void*)

WRITE_DEFAULT(Float, float)
WRITE_DEFAULT(Bool, PropertyByte)
WRITE_DEFAULT(Int, int)
WRITE_DEFAULT(Unsigned, unsigned)
WRITE_DEFAULT(Short, short)
WRITE_DEFAULT(UShort, PropertyUShort)
WRITE_DEFAULT(Name, const Name*)
WRITE_DEFAULT(Point2, const PropertyPair*)
WRITE_DEFAULT(Point3, const PropertyTriple*)
WRITE_DEFAULT(Rotation, const PropertyQuad*)
WRITE_DEFAULT(Matrix, const PropertyMatrix*)
WRITE_DEFAULT(Color, const PropertyTriple*)
WRITE_DEFAULT(ColorA, const PropertyQuad*)
WRITE_DEFAULT(Object, unsigned)
WRITE_DEFAULT(Entity, EntityView*)
WRITE_DEFAULT(Pointer, const void*)

unsigned* InterfaceIDAddress(InterfaceStorage* self) { return &self->id; }
void SetInterfaceID(InterfaceStorage* self, const unsigned* id) { self->id = *id; }
Name* InterfaceName(InterfaceStorage* self) { return &self->name; }

void SetSourceFilename(InterfaceStorage*, const Name*) {}
int Hook120() { return 1; }
void Hook124() {}
int Hook148() { return 1; }
void Hook14C() {}

// Erase the signatures only for address storage. Null slots have no base
// implementation. The last word is zero in the aligned Wii data range.
#define METHOD(name) reinterpret_cast<Method>(name)
Method interfaceTable[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    METHOD(IsAnimated),
    0, 0, 0, 0, 0, 0, 0,
    METHOD(SupportsAddition), METHOD(AddProperty), METHOD(MakeCollection), METHOD(RemoveProperty),
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    METHOD(ReadFloat), METHOD(ReadBool), METHOD(ReadInt), METHOD(ReadUnsigned),
    METHOD(ReadShort), METHOD(ReadUShort), METHOD(ReadName), METHOD(ReadPoint2),
    METHOD(ReadPoint3), METHOD(ReadRotation), METHOD(ReadMatrix), METHOD(ReadColor),
    METHOD(ReadColorA), METHOD(ReadObject), METHOD(ReadEntity), METHOD(ReadPointer),
    METHOD(WriteFloat), METHOD(WriteBool), METHOD(WriteInt), METHOD(WriteUnsigned),
    METHOD(WriteShort), METHOD(WriteUShort), METHOD(WriteName), METHOD(WritePoint2),
    METHOD(WritePoint3), METHOD(WriteRotation), METHOD(WriteMatrix), METHOD(WriteColor),
    METHOD(WriteColorA), METHOD(WriteObject), METHOD(WriteEntity), METHOD(WritePointer),
    METHOD(SetSourceFilename), METHOD(Hook120), Hook124, Hook128, Hook12C, Hook130,
    METHOD(Hook134), Hook138, Hook13C, Hook140, Hook144, METHOD(Hook148), Hook14C,
    METHOD(DestroyInterface), 0
};
#endif
}
