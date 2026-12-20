#include "Components/PropertyDescriptor.h"
#include "NiSystem/NiMemObject.h"

inline void ReleaseField(Name* field) {
    if (field)
        ReleaseName(field);
}

extern "C" PropertyDescriptor* DestroyDescriptor(PropertyDescriptor* self, int mode) {
    if (self) {
        ReleaseField(&self->fields[3]);
        ReleaseField(&self->fields[2]);
        ReleaseField(&self->fields[1]);
        ReleaseField(&self->fields[0]);
        if (mode > 0)
            NiDeleteObject(self, sizeof(PropertyDescriptor));
    }
    return self;
}
