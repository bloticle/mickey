#include "Components/ComponentProperties.h"

#ifndef LIGHT_UPDATES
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
#else
struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};
struct LightNode : Unresolved<8, 0x10> {
    virtual const NiRTTI* GetRTTI() const = 0;
    char unknown04[0xB4];
    unsigned revision;
    char unknownBC[0x24];
    float dimmer;
    PropertyTriple ambient, diffuse, specular;
};
struct SpotLightNode : LightNode {
    char unknown108[0x1C];
    float outer, inner, exponent;
    float outerCos, innerCos;
};
struct JPSLightComponent {
    char unknown00[0x74];
    LightNode* node;
};

extern "C" {
extern const NiRTTI spotType;
extern const float pi, halfTurn;
double Cosine(double);
void WriteColor(void*, const PropertyTriple&);
void WriteLightFloat(void*, const float&);
void WriteType(void*, const Name&);
void RebuildLight(JPSLightComponent*);

inline bool IsSpot(const LightNode* node) {
    for (const NiRTTI* type = node->GetRTTI(); type; type = type->base)
        if (type == &spotType)
            return true;
    return false;
}

inline SpotLightNode* AsSpot(LightNode* node) {
    if (!node)
        return 0;
    return IsSpot(node) ? static_cast<SpotLightNode*>(node) : 0;
}

#ifdef RANGE_LightSetType
void LightSetType(JPSLightComponent* self, void* property, const Name& value) {
    WriteType(property, value);
    RebuildLight(self);
}
#endif

// Node setters

#ifdef RANGE_LightSetAmbient
void LightSetAmbient(JPSLightComponent* self, void* property, const PropertyTriple& value) {
    WriteColor(property, value);
    LightNode* node = self->node;
    if (node) {
        node->ambient = value;
        ++node->revision;
    }
}
#endif

#ifdef RANGE_LightSetDiffuse
void LightSetDiffuse(JPSLightComponent* self, void* property, const PropertyTriple& value) {
    WriteColor(property, value);
    LightNode* node = self->node;
    if (node) {
        node->diffuse = value;
        ++node->revision;
    }
}
#endif

#ifdef RANGE_LightSetSpecular
void LightSetSpecular(JPSLightComponent* self, void* property, const PropertyTriple& value) {
    WriteColor(property, value);
    LightNode* node = self->node;
    if (node) {
        node->specular = value;
        ++node->revision;
    }
}
#endif

#ifdef RANGE_LightSetDimmer
void LightSetDimmer(JPSLightComponent* self, void* property, const float& value) {
    WriteLightFloat(property, value);
    LightNode* node = self->node;
    if (node) {
        node->dimmer = value;
        ++node->revision;
    }
}
#endif

#ifdef RANGE_LightSetInner
void LightSetInner(JPSLightComponent* self, void* property, const float& value) {
    WriteLightFloat(property, value);
    SpotLightNode* node = AsSpot(self->node);
    if (node) {
        node->inner = value;
        node->innerCos = Cosine(pi * value / halfTurn);
        ++node->revision;
    }
}
#endif

#ifdef RANGE_LightSetOuter
void LightSetOuter(JPSLightComponent* self, void* property, const float& value) {
    WriteLightFloat(property, value);
    SpotLightNode* node = AsSpot(self->node);
    if (node) {
        node->outer = value;
        node->outerCos = Cosine(pi * value / halfTurn);
        ++node->revision;
    }
}
#endif
}
#endif
