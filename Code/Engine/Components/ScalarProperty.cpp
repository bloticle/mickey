#include "Components/ComponentProperties.h"

// A descriptor supplies the concrete read and write callbacks for a scalar.
typedef SCALAR_TYPE Scalar;
struct ScalarValue : PropertyValue {
    Scalar data;
};

struct ScalarDescriptor : PropertyDescriptor {
    void (*write)(ComponentProperties*, ScalarValue*, const Scalar*);
    const Scalar* (*read)(ComponentProperties*, ScalarValue*);
};

#ifdef InitElement
inline void SetComponents(PropertyPair& value, float x, float y) {
    value.x = x;
    value.y = y;
}
inline void SetComponents(PropertyTriple& value, float x, float y, float z) {
    value.x = x;
    value.y = y;
    value.z = z;
}
inline void SetComponents(PropertyQuad& value, float x, float y, float z, float w) {
    value.x = x;
    value.y = y;
    value.z = z;
    value.w = w;
}

extern "C" {
extern Name primitiveName;
#ifdef RANGE_NameScalar
void AssignInternedName(Name*, const Name*);
#endif

void InitElement(ScalarValue*, const void*, unsigned) {}

#ifdef RANGE_MatrixScalar
// The Wii matrix initializer alternates loads and stores in row order.
#pragma push
#pragma scheduling off
#endif
void InitScalar(ScalarValue* self, const Scalar* input) {
#ifdef RANGE_NameScalar
    AssignInternedName(&self->data, input);
#elif defined(RANGE_ObjectScalar)
    self->data = 0;
#elif defined(RANGE_Point2Scalar) || defined(RANGE_Point3Scalar) || defined(RANGE_ColorScalar) || defined(RANGE_ColorAScalar)
    Scalar value;
#if defined(RANGE_Point2Scalar)
    SetComponents(value, input->x, input->y);
#elif defined(RANGE_ColorAScalar)
    SetComponents(value, input->x, input->y, input->z, input->w);
#else
    SetComponents(value, input->x, input->y, input->z);
#endif
    self->data = value;
#elif defined(RANGE_MatrixScalar)
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 3; ++column)
            self->data.values[row][column] = input->values[row][column];
#else
    self->data = *input;
#endif
}

#ifdef RANGE_MatrixScalar
#pragma pop
#endif

}
#include "Components/PropertyMetadata.h"

extern "C" {
void ResizeScalar(ScalarValue*, unsigned) {}
unsigned ScalarSize(ScalarValue*) { return 1; }
int IsArrayValue(ScalarValue*) { return 0; }
const Name* PrimitiveName(ScalarValue*) { return &primitiveName; }
}
#endif

extern "C" {
#ifdef WriteScalar
void WriteScalar(ScalarValue* self, ComponentProperties* owner, const Scalar* input) {
    static_cast<ScalarDescriptor*>(self->Descriptor())->write(owner, self, input);
}

#endif
#ifdef ReadScalar
const Scalar* ReadScalar(ScalarValue* self, ComponentProperties* owner) {
    return static_cast<ScalarDescriptor*>(self->Descriptor())->read(owner, self);
}

#endif
#ifdef GetDescriptor
PropertyDescriptor* GetDescriptor(ScalarValue* self) {
    return self->Descriptor();
}

ScalarValue* CloneValue(ScalarValue* self) {
    ScalarValue* copy = static_cast<ScalarValue*>(self->Descriptor()->CreateValue());
#ifdef RANGE_NameScalar
    CopyInternedName(&copy->data, self->data);
#else
    copy->data = self->data;
#endif
    return copy;
}

void WriteElement(ScalarValue*, ComponentProperties*, const void*, unsigned) {}

#ifdef RANGE_IntScalar
const Scalar* IntStorage(ScalarValue* self) { return &self->data; }
#endif

#ifdef StoreScalar
void StoreScalar(ScalarValue* self, const Scalar* input) { self->data = *input; }
const Scalar* ScalarStorage(ScalarValue* self) { return &self->data; }
#endif
#endif
}
