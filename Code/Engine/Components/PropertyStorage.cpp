#include "Components/ComponentProperties.h"
#include "NiSystem/NiMemObject.h"

// Construction installs the common value table before a property-specific
// factory replaces it. The intermediate table has no registered descriptor.
template<class T> struct ValueStorage {
    const void* dispatch;
    T data;
};

extern "C" {
#ifdef InitFloat
extern const char floatTable[], boolTable[], intTable[];
extern const float zero;

ValueStorage<float>* InitFloat(ValueStorage<float>* self) {
    self->dispatch = floatTable;
    self->data = zero;
    return self;
}
ValueStorage<PropertyByte>* InitBool(ValueStorage<PropertyByte>* self) {
    self->dispatch = boolTable;
    self->data = 0;
    return self;
}
ValueStorage<int>* InitInt(ValueStorage<int>* self) {
    self->dispatch = intTable;
    self->data = 0;
    return self;
}
#endif

#ifdef InitName
extern const char nameTable[];
void DefaultName(Name*);
ValueStorage<Name>* InitName(ValueStorage<Name>* self) {
    self->dispatch = nameTable;
    Name initial;
    DefaultName(&initial);
    RetainName(&initial);
    self->data = initial;
    ReleaseName(&initial);
    return self;
}
#endif

#ifdef InitEntity
extern const char entityTable[];
ValueStorage<EntityView*>* InitEntity(ValueStorage<EntityView*>* self) {
    self->dispatch = entityTable;
    self->data = 0;
    return self;
}
#endif

#ifdef InitUnsigned
extern const char unsignedTable[], pairTable[], tripleTable[], matrixTable[], objectTable[];
extern PropertyPair defaultPair;
extern PropertyTriple defaultTriple;
extern const PropertyMatrix defaultMatrix;

ValueStorage<unsigned>* InitUnsigned(ValueStorage<unsigned>* self) {
    self->dispatch = unsignedTable;
    self->data = 0;
    return self;
}
ValueStorage<PropertyPair>* InitPair(ValueStorage<PropertyPair>* self) {
    self->dispatch = pairTable;
    self->data.x = defaultPair.x;
    self->data.y = defaultPair.y;
    return self;
}
ValueStorage<PropertyTriple>* InitTriple(ValueStorage<PropertyTriple>* self) {
    self->dispatch = tripleTable;
    self->data.x = defaultTriple.x;
    self->data.y = defaultTriple.y;
    self->data.z = defaultTriple.z;
    return self;
}
ValueStorage<PropertyMatrix>* InitMatrix(ValueStorage<PropertyMatrix>* self) {
    self->dispatch = matrixTable;
    self->data = defaultMatrix;
    return self;
}
ValueStorage<void*>* InitObject(ValueStorage<void*>* self) {
    self->dispatch = objectTable;
    self->data = 0;
    return self;
}
#endif

#ifdef InitColor
typedef ValueStorage<SCALAR_TYPE> ColorValue;
extern const char colorTable[];
extern SCALAR_TYPE defaultColor;
ColorValue* InitColor(ColorValue* self) {
    self->dispatch = colorTable;
    self->data.x = defaultColor.x;
    self->data.y = defaultColor.y;
    self->data.z = defaultColor.z;
#ifdef RANGE_StorageColorA
    self->data.w = defaultColor.w;
#endif
    return self;
}
#endif

#ifdef DestroyStorage
typedef SCALAR_TYPE Element;
#ifdef RANGE_StorageDestroyNameScalar
typedef ValueStorage<Name> Storage;
#else
typedef ValueStorage<PropertyArray<Element> > Storage;
struct Allocator { Allocator() {} };
void FreeItems(const Allocator&, Element*);
void DestroyNames(PropertyArray<Name>*);
#endif

Storage* DestroyStorage(Storage* self, int mode) {
    if (self) {
        if (&self->data) {
#ifdef RANGE_StorageDestroyNameScalar
            ReleaseName(&self->data);
#elif defined(RANGE_StorageDestroyNameCollection)
            DestroyNames(&self->data);
#else
            if (self->data.data) {
                self->data.count = 0;
                FreeItems(Allocator(), self->data.data);
                self->data.data = 0;
            }
            self->data.capacity = 0;
#endif
        }
        if (mode > 0)
            NiDeleteObject(self, sizeof(Storage));
    }
    return self;
}
#endif
}
