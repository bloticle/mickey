#include "Components/ComponentProperties.h"

// Hardware Light Affected Entities has a dedicated element writer. Its
// descriptor is known statically, so there is no virtual descriptor lookup.
struct AffectedEntitiesDescriptor : PropertyDescriptor {
    void (*write)();
    void (*read)();
    void (*writeElement)(ComponentProperties*, PropertyValue*, JPSGeneralEntity* const*, unsigned);
};

extern "C" {
extern AffectedEntitiesDescriptor* affectedEntities;

void WriteAffectedEntity(PropertyValue* self, ComponentProperties* owner,
                         JPSGeneralEntity* const* entity, unsigned index) {
    affectedEntities->writeElement(owner, self, entity, index);
}
}
