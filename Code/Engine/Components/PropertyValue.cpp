#include "Components/ComponentProperties.h"

extern "C" PropertyValue* FindValue(ComponentProperties* self, PropertyDescriptor* descriptor, int) {
    if (descriptor->HasAccessor())
        return descriptor->Access(self);
    unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i) {
        PropertyValue* value = self->values[static_cast<unsigned short>(i)];
        if (value->GetName()->text == descriptor->fields[0].text)
            return value;
    }
    return 0;
}
