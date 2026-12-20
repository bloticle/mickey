#include "Components/JPSComponentTemplate.h"
#include "NiSystem/NiMemObject.h"

#if defined(RANGE_PropertyReferences)

extern "C" void UpdateEntityPointer(JPSPropertyTemplate* entry) {
    int count = entry->count;
    for (int i = 0; i < count; ++i) {
        EntityReference* ref = static_cast<EntityReference*>(entry->items[(unsigned short)i]);
        if (!IsNullID(&ref->id)) {
            JPSEntityTemplate* entityTemplate = FindEntityTemplate(registry, &ref->id);
            if (!entityTemplate)
                return;
            ref->instance = entityTemplate->instance;
        } else {
            ref->instance = 0;
        }
    }
}

#elif defined(RANGE_PropertyRegistry)

extern "C" JPSGeneralEntity* FindEntity(JPSTemplateManager* manager, const unsigned* id) {
    if (IsNullID(id))
        return 0;
    JPSEntityTemplate* entityTemplate = FindEntityTemplate(manager, id);
    if (entityTemplate == 0)
        return 0;
    return entityTemplate->instance;
}

#else

extern "C" JPSEntityTemplate* InitEntityTemplate(JPSEntityTemplate* self) {
    self->name.text = emptyName;
    memset(&self->id, 0, sizeof(self->id));
    memset(&self->parentID, 0, sizeof(self->parentID));
    self->unknown0C = 0;
    self->defaults = 0;
    self->count = 0;
    self->capacity = 0;
    self->parent = 0;
    self->unknown1C = 0;
    self->references = 0;
    self->instance = 0;
    return self;
}

extern "C" {
void FreeDefaults(void*, JPSComponentTemplate**);
}

extern "C" __declspec(noinline) JPSEntityTemplate* DestroyEntityTemplate(JPSEntityTemplate* self, short destroy) {
    if (self) {
        int count = self->count;
        while (count--)
            DestroyDefaults(self->defaults[(unsigned short)count], 1);
        ClearArray(&self->defaults, &self->count, &self->capacity, FreeDefaults);
        if (self)
            ReleaseName(&self->name);
        if (destroy > 0)
            NiDeleteObject(self, sizeof(JPSEntityTemplate));
    }
    return self;
}

extern "C" void RetainEntityTemplate(JPSEntityTemplate* self) {
    ++self->references;
}
extern "C" __declspec(noinline) void ReleaseEntityTemplate(JPSEntityTemplate* self) {
    if (--self->references == 0) {
        if (self->parent)
            ReleaseEntityTemplate(self->parent);
        DestroyEntityTemplate(self, 1);
    }
}

#endif
