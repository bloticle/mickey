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

extern "C" {
extern Name primitiveName;

void InitElement(ScalarValue*, const void*, unsigned) {}

void InitScalar(ScalarValue* self, const Scalar* input) {
    self->data = *input;
}

unsigned char ExternalAsset(ScalarValue* self) {
    return self->Descriptor()->externalAsset;
}

const Name* Description(ScalarValue* self) {
    return &self->Descriptor()->fields[3];
}

const Name* SemanticType(ScalarValue* self) {
    return &self->Descriptor()->fields[2];
}

const Name* DisplayName(ScalarValue* self) {
    return &self->Descriptor()->fields[1];
}

const Name* PropertyName(ScalarValue* self) {
    return &self->Descriptor()->fields[0];
}

void ResizeScalar(ScalarValue*, unsigned) {}
unsigned ScalarSize(ScalarValue*) { return 1; }
int IsArrayValue(ScalarValue*) { return 0; }
const Name* PrimitiveName(ScalarValue*) { return &primitiveName; }

void WriteScalar(ScalarValue* self, ComponentProperties* owner, const Scalar* input) {
    static_cast<ScalarDescriptor*>(self->Descriptor())->write(owner, self, input);
}

const Scalar* ReadScalar(ScalarValue* self, ComponentProperties* owner) {
    return static_cast<ScalarDescriptor*>(self->Descriptor())->read(owner, self);
}

PropertyDescriptor* GetDescriptor(ScalarValue* self) {
    return self->Descriptor();
}

ScalarValue* CloneValue(ScalarValue* self) {
    ScalarValue* copy = static_cast<ScalarValue*>(self->Descriptor()->CreateValue());
    copy->data = self->data;
    return copy;
}

void WriteElement(ScalarValue*, ComponentProperties*, const void*, unsigned) {}

#ifdef RANGE_IntScalar
const Scalar* IntStorage(ScalarValue* self) { return &self->data; }
#endif

void StoreScalar(ScalarValue* self, const Scalar* input) { self->data = *input; }
const Scalar* ScalarStorage(ScalarValue* self) { return &self->data; }
}
