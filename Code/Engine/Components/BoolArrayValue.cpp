#include "Components/ComponentProperties.h"

extern "C" BoolArray* GetArray(PropertyValue* value) {
    return &static_cast<BoolArrayValue*>(value)->items;
}
