#ifdef RANGE_JPSGeneralEntity
#pragma use_lmw_stmw on
// SEME4Q module 1, .text [0x1EE208, 0x1EFD1C). See docs/JPSGeneralEntity.md.
// Partial interfaces. Unidentified slots reserve their observed vtable positions.
struct NiFixedString;
struct NiEntityRenderingContext;
struct NiEntityErrorInterface;
struct PropertyNames;
struct NiPoint2;
struct NiPoint3;
struct NiQuaternion;
struct NiMatrix3;
struct NiColor;
struct NiColorA;
struct NiObject;
struct NiEntityInterface;

struct NiEntityComponentInterface {
    virtual void unknown_08() = 0;
    virtual void unknown_0C() = 0;
    virtual void unknown_10() = 0;
    virtual void unknown_14() = 0;
    virtual void unknown_18() = 0;
    virtual void unknown_1C() = 0;
    virtual void unknown_20() = 0;
    virtual void unknown_24() = 0;
    virtual void unknown_28() = 0;
    virtual void unknown_2C() = 0;
    virtual void unknown_30() = 0;
    virtual void BuildVisibleSet(NiEntityRenderingContext* context, NiEntityErrorInterface* errors) = 0;
    virtual void GetPropertyNames(PropertyNames& names) = 0;
    virtual unsigned char CanResetProperty(const NiFixedString& property, bool& result) = 0;
    virtual unsigned char ResetProperty(const NiFixedString& property) = 0;
    virtual unsigned char MakePropertyUnique(const NiFixedString& property, bool& result) = 0;
    virtual void unknown_48() = 0;
    virtual void unknown_4C() = 0;
    virtual void unknown_50() = 0;
    virtual void unknown_54() = 0;
    virtual unsigned char GetDisplayName(const NiFixedString& property, NiFixedString& value) = 0;
    virtual unsigned char SetDisplayName(const NiFixedString& property, const NiFixedString& value) = 0;
    virtual unsigned char GetPrimitiveType(const NiFixedString& property, NiFixedString& value) = 0;
    virtual unsigned char SetPrimitiveType(const NiFixedString& property, const NiFixedString& value) = 0;
    virtual unsigned char GetSemanticType(const NiFixedString& property, NiFixedString& value) = 0;
    virtual unsigned char SetSemanticType(const NiFixedString& property, const NiFixedString& value) = 0;
    virtual unsigned char GetDescription(const NiFixedString& property, NiFixedString& value) = 0;
    virtual unsigned char SetDescription(const NiFixedString& property, const NiFixedString& value) = 0;
    virtual unsigned char GetCategory(const NiFixedString& property, NiFixedString& value) = 0;
    virtual unsigned char IsPropertyReadOnly(const NiFixedString& property, bool& result) = 0;
    virtual unsigned char IsPropertyUnique(const NiFixedString& property, bool& result) = 0;
    virtual unsigned char IsPropertySerializable(const NiFixedString& property, bool& result) = 0;
    virtual unsigned char IsPropertyInheritable(const NiFixedString& property, bool& result) = 0;
    virtual unsigned char IsExternalAssetPath(const NiFixedString& property, unsigned index, bool& result) = 0;
    virtual unsigned char GetElementCount(const NiFixedString& property, unsigned& count) = 0;
    virtual unsigned char SetElementCount(const NiFixedString& property, unsigned count, bool& changed) = 0;
    virtual unsigned char IsCollection(const NiFixedString& property, bool& result) = 0;
    virtual unsigned char GetPropertyData_Float(const NiFixedString& property, float& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_Bool(const NiFixedString& property, bool& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_Int(const NiFixedString& property, int& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_Unsigned(const NiFixedString& property, unsigned& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_Short(const NiFixedString& property, short& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_Unsigned_Short(const NiFixedString& property, unsigned short& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiFixedString(const NiFixedString& property, NiFixedString& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiPoint2(const NiFixedString& property, NiPoint2& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiPoint3(const NiFixedString& property, NiPoint3& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiQuaternion(const NiFixedString& property, NiQuaternion& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiMatrix3(const NiFixedString& property, NiMatrix3& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiColor(const NiFixedString& property, NiColor& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiColorA(const NiFixedString& property, NiColorA& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiObject(const NiFixedString& property, NiObject*& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_NiEntityInterface(const NiFixedString& property, NiEntityInterface*& value, unsigned index) = 0;
    virtual unsigned char GetPropertyData_Buffer(const NiFixedString& property, void*& data, unsigned& size, unsigned index) = 0;
    virtual unsigned char SetPropertyData_Float(const NiFixedString& property, float value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_Bool(const NiFixedString& property, bool value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_Int(const NiFixedString& property, int value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_Unsigned(const NiFixedString& property, unsigned value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_Short(const NiFixedString& property, short value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_Unsigned_Short(const NiFixedString& property, unsigned short value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiFixedString(const NiFixedString& property, const NiFixedString& value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiPoint2(const NiFixedString& property, const NiPoint2& value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiPoint3(const NiFixedString& property, const NiPoint3& value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiQuaternion(const NiFixedString& property, const NiQuaternion& value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiMatrix3(const NiFixedString& property, const NiMatrix3& value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiColor(const NiFixedString& property, const NiColor& value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiColorA(const NiFixedString& property, const NiColorA& value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiObject(const NiFixedString& property, NiObject* value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_NiEntityInterface(const NiFixedString& property, NiEntityInterface* value, unsigned index) = 0;
    virtual unsigned char SetPropertyData_Buffer(const NiFixedString& property, const void* data, unsigned size, unsigned index) = 0;
};

struct JPSGeneralEntity {
    unsigned char unknown00[0x18];
    NiEntityComponentInterface** components;
    unsigned unknown1C;
    unsigned componentCount;
    unsigned char unknown24[0x10];
    unsigned char hidden;
};

extern "C" {
void JPSGeneralEntity_BuildVisibleSet(JPSGeneralEntity* entity, NiEntityRenderingContext* context, NiEntityErrorInterface* errors) {
    if (!entity->hidden) {
        unsigned count = entity->componentCount;
        for (unsigned i = 0; i < count; ++i)
            entity->components[i]->BuildVisibleSet(context, errors);
    }
}

void JPSGeneralEntity_GetPropertyNames(JPSGeneralEntity* entity, PropertyNames& names) {
    for (unsigned i = 0; i < entity->componentCount; ++i)
        entity->components[i]->GetPropertyNames(names);
}

bool JPSGeneralEntity_CanResetProperty(JPSGeneralEntity* entity, const NiFixedString& property, bool& result) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->CanResetProperty(property, result))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_ResetProperty(JPSGeneralEntity* entity, const NiFixedString& property) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->ResetProperty(property))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_MakePropertyUnique(JPSGeneralEntity* entity, const NiFixedString& property, bool& result) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->MakePropertyUnique(property, result))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetDisplayName(JPSGeneralEntity* entity, const NiFixedString& property, NiFixedString& value) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetDisplayName(property, value))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetDisplayName(JPSGeneralEntity* entity, const NiFixedString& property, const NiFixedString& value) { return false; }

bool JPSGeneralEntity_GetPrimitiveType(JPSGeneralEntity* entity, const NiFixedString& property, NiFixedString& value) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPrimitiveType(property, value))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPrimitiveType(JPSGeneralEntity* entity, const NiFixedString& property, const NiFixedString& value) { return false; }

bool JPSGeneralEntity_GetSemanticType(JPSGeneralEntity* entity, const NiFixedString& property, NiFixedString& value) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetSemanticType(property, value))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetSemanticType(JPSGeneralEntity* entity, const NiFixedString& property, const NiFixedString& value) { return false; }

bool JPSGeneralEntity_GetDescription(JPSGeneralEntity* entity, const NiFixedString& property, NiFixedString& value) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetDescription(property, value))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetDescription(JPSGeneralEntity* entity, const NiFixedString& property, const NiFixedString& value) { return false; }

bool JPSGeneralEntity_GetCategory(JPSGeneralEntity* entity, const NiFixedString& property, NiFixedString& value) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetCategory(property, value))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_IsPropertyReadOnly(JPSGeneralEntity* entity, const NiFixedString& property, bool& result) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->IsPropertyReadOnly(property, result))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_IsPropertyUnique(JPSGeneralEntity* entity, const NiFixedString& property, bool& result) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->IsPropertyUnique(property, result))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_IsPropertySerializable(JPSGeneralEntity* entity, const NiFixedString& property, bool& result) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->IsPropertySerializable(property, result))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_IsPropertyInheritable(JPSGeneralEntity* entity, const NiFixedString& property, bool& result) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->IsPropertyInheritable(property, result))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_IsExternalAssetPath(JPSGeneralEntity* entity, const NiFixedString& property, unsigned index, bool& result) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->IsExternalAssetPath(property, index, result))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetElementCount(JPSGeneralEntity* entity, const NiFixedString& property, unsigned& count) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetElementCount(property, count))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetElementCount(JPSGeneralEntity* entity, const NiFixedString& property, unsigned count, bool& changed) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetElementCount(property, count, changed))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_IsCollection(JPSGeneralEntity* entity, const NiFixedString& property, bool& result) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->IsCollection(property, result))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_Float(JPSGeneralEntity* entity, const NiFixedString& property, float& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_Float(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_Bool(JPSGeneralEntity* entity, const NiFixedString& property, bool& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_Bool(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_Int(JPSGeneralEntity* entity, const NiFixedString& property, int& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_Int(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_Unsigned(JPSGeneralEntity* entity, const NiFixedString& property, unsigned& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_Unsigned(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_Short(JPSGeneralEntity* entity, const NiFixedString& property, short& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_Short(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_Unsigned_Short(JPSGeneralEntity* entity, const NiFixedString& property, unsigned short& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_Unsigned_Short(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiFixedString(JPSGeneralEntity* entity, const NiFixedString& property, NiFixedString& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiFixedString(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiPoint2(JPSGeneralEntity* entity, const NiFixedString& property, NiPoint2& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiPoint2(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiPoint3(JPSGeneralEntity* entity, const NiFixedString& property, NiPoint3& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiPoint3(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiQuaternion(JPSGeneralEntity* entity, const NiFixedString& property, NiQuaternion& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiQuaternion(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiMatrix3(JPSGeneralEntity* entity, const NiFixedString& property, NiMatrix3& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiMatrix3(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiColor(JPSGeneralEntity* entity, const NiFixedString& property, NiColor& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiColor(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiColorA(JPSGeneralEntity* entity, const NiFixedString& property, NiColorA& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiColorA(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiObject(JPSGeneralEntity* entity, const NiFixedString& property, NiObject*& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiObject(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_NiEntityInterface(JPSGeneralEntity* entity, const NiFixedString& property, NiEntityInterface*& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_NiEntityInterface(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_GetPropertyData_Buffer(JPSGeneralEntity* entity, const NiFixedString& property, void*& data, unsigned& size, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->GetPropertyData_Buffer(property, data, size, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_Float(JPSGeneralEntity* entity, const NiFixedString& property, float value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_Float(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_Bool(JPSGeneralEntity* entity, const NiFixedString& property, bool value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_Bool(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_Int(JPSGeneralEntity* entity, const NiFixedString& property, int value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_Int(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_Unsigned(JPSGeneralEntity* entity, const NiFixedString& property, unsigned value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_Unsigned(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_Short(JPSGeneralEntity* entity, const NiFixedString& property, short value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_Short(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_Unsigned_Short(JPSGeneralEntity* entity, const NiFixedString& property, unsigned short value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_Unsigned_Short(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiFixedString(JPSGeneralEntity* entity, const NiFixedString& property, const NiFixedString& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiFixedString(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiPoint2(JPSGeneralEntity* entity, const NiFixedString& property, const NiPoint2& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiPoint2(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiPoint3(JPSGeneralEntity* entity, const NiFixedString& property, const NiPoint3& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiPoint3(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiQuaternion(JPSGeneralEntity* entity, const NiFixedString& property, const NiQuaternion& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiQuaternion(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiMatrix3(JPSGeneralEntity* entity, const NiFixedString& property, const NiMatrix3& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiMatrix3(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiColor(JPSGeneralEntity* entity, const NiFixedString& property, const NiColor& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiColor(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiColorA(JPSGeneralEntity* entity, const NiFixedString& property, const NiColorA& value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiColorA(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiObject(JPSGeneralEntity* entity, const NiFixedString& property, NiObject* value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiObject(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_NiEntityInterface(JPSGeneralEntity* entity, const NiFixedString& property, NiEntityInterface* value, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_NiEntityInterface(property, value, index))
            return true;
    }
    return false;
}

bool JPSGeneralEntity_SetPropertyData_Buffer(JPSGeneralEntity* entity, const NiFixedString& property, const void* data, unsigned size, unsigned index) {
    for (unsigned i = 0; i < entity->componentCount; ++i) {
        if (entity->components[i]->SetPropertyData_Buffer(property, data, size, index))
            return true;
    }
    return false;
}
}
#endif

#ifdef RANGE_JPSGeneralEntityTime
// SEME4Q REL .text [0x1EFD1C, 0x1EFF50). Partial layouts from observed accesses.
// The clock fields and time getter names remain provisional. The component
// interface is a secondary base at offset 8 in JPS components.
#pragma use_lmw_stmw on
struct NiFixedString;
struct EntityComponentView {
    virtual void unknown_08() = 0;
    virtual void unknown_0C() = 0;
    virtual void unknown_10() = 0;
    virtual void unknown_14() = 0;
    virtual void unknown_18() = 0;
    virtual void unknown_1C() = 0;
    virtual void unknown_20() = 0;
    virtual void unknown_24() = 0;
    virtual void unknown_28() = 0;
    virtual void unknown_2C() = 0;
    virtual void unknown_30() = 0;
    virtual void unknown_34() = 0;
    virtual void unknown_38() = 0;
    virtual void unknown_3C() = 0;
    virtual void unknown_40() = 0;
    virtual void unknown_44() = 0;
    virtual void unknown_48() = 0;
    virtual void unknown_4C() = 0;
    virtual void unknown_50() = 0;
    virtual void unknown_54() = 0;
    virtual void unknown_58() = 0;
    virtual void unknown_5C() = 0;
    virtual void unknown_60() = 0;
    virtual void unknown_64() = 0;
    virtual void unknown_68() = 0;
    virtual void unknown_6C() = 0;
    virtual void unknown_70() = 0;
    virtual void unknown_74() = 0;
    virtual void unknown_78() = 0;
    virtual void unknown_7C() = 0;
    virtual void unknown_80() = 0;
    virtual void unknown_84() = 0;
    virtual void unknown_88() = 0;
    virtual void unknown_8C() = 0;
    virtual void unknown_90() = 0;
    virtual void unknown_94() = 0;
    virtual void unknown_98() = 0;
    virtual void unknown_9C() = 0;
    virtual void unknown_A0() = 0;
    virtual void unknown_A4() = 0;
    virtual void unknown_A8() = 0;
    virtual void unknown_AC() = 0;
    virtual void unknown_B0() = 0;
    virtual void unknown_B4() = 0;
    virtual void unknown_B8() = 0;
    virtual void unknown_BC() = 0;
    virtual void unknown_C0() = 0;
    virtual void unknown_C4() = 0;
    virtual void unknown_C8() = 0;
    virtual void unknown_CC() = 0;
    virtual void unknown_D0() = 0;
    virtual void unknown_D4() = 0;
    virtual void unknown_D8() = 0;
    virtual void unknown_DC() = 0;
    virtual void unknown_E0() = 0;
    virtual void unknown_E4() = 0;
    virtual void unknown_E8() = 0;
    virtual void unknown_EC() = 0;
    virtual void unknown_F0() = 0;
    virtual void unknown_F4() = 0;
    virtual void unknown_F8() = 0;
    virtual void unknown_FC() = 0;
    virtual void unknown_100() = 0;
    virtual void unknown_104() = 0;
    virtual void unknown_108() = 0;
    virtual void unknown_10C() = 0;
    virtual void unknown_110() = 0;
    virtual void unknown_114() = 0;
    virtual void unknown_118() = 0;
    virtual void SetSourceFilename(const NiFixedString&) = 0;
    virtual void unknown_120() = 0;
    virtual void unknown_124() = 0;
    virtual void unknown_128() = 0;
    virtual void unknown_12C() = 0;
    virtual void unknown_130() = 0;
    virtual void unknown_134() = 0;
    virtual void unknown_138() = 0;
    virtual void unknown_13C() = 0;
    virtual void unknown_140() = 0;
    virtual void unknown_144() = 0;
    virtual void unknown_148() = 0;
    virtual void unknown_14C() = 0;
    virtual void unknown_150() = 0;
    virtual void unknown_154() = 0;
    virtual void unknown_158() = 0;
    virtual void unknown_15C() = 0;
    virtual void unknown_160() = 0;
    virtual void unknown_164() = 0;
    virtual void unknown_168() = 0;
    virtual void unknown_16C() = 0;
    virtual void unknown_170() = 0;
    virtual int IsJpsComponent() = 0;
};

struct RefObjectView { virtual void unknown() = 0; unsigned references; };

struct JPSComponentTimeView : RefObjectView, EntityComponentView {
    char unknown0C[20];
    unsigned char unused : 1;
    unsigned char paused : 1;
    unsigned char useDilatedTime : 1;
};

struct EntityTimeView {
    char reserved[24];
    EntityComponentView** components;
    unsigned capacity, count;
    char unknown[28];
    unsigned char useDilatedTime, paused;
};

struct EntityClockView {
    char reserved[16];
    double elapsed, scaledElapsed;
    char unknown[32];
    float delta, scaledDelta;
    char unknown2[16];
    float timeScale;
};
extern "C" {
// These constants belong to separate shared locations in the retail pool.
extern const float kEntityTimeZero;
extern const float kEntityTimeOne;
extern EntityClockView* g_entityClock;
void NiEntityInterface_SetSourceFilename(void*, const NiFixedString&);
void JPSGeneralEntity_SetSourceFilename(EntityTimeView* entity, const NiFixedString& file) {
    NiEntityInterface_SetSourceFilename(reinterpret_cast<char*>(entity) + 8, file);
    unsigned count = entity->count;
    for (unsigned i = 0; i < count; ++i)
        entity->components[i]->SetSourceFilename(file);
}

float JPSGeneralEntity_GetDeltaTime(EntityTimeView* entity) {
    float dt = kEntityTimeZero;
    if (!entity->paused)
        dt = entity->useDilatedTime ? g_entityClock->scaledDelta : g_entityClock->delta;
    return dt;
}

float JPSGeneralEntity_GetTime(EntityTimeView* entity) {
    return entity->useDilatedTime ? (float)g_entityClock->scaledElapsed : (float)g_entityClock->elapsed;
}

float JPSGeneralEntity_GetRelativeTimeDilationFactor(EntityTimeView* entity) {
    float factor = kEntityTimeOne;
    float scale = g_entityClock->timeScale;
    if (!entity->useDilatedTime && kEntityTimeZero != scale)
        factor /= scale;
    return factor;
}

void JPSGeneralEntity_SetUseDilatedTime(EntityTimeView* entity, bool state) {
    entity->useDilatedTime = state;
    unsigned offset;
    EntityComponentView* component;
    int count = entity->count;
    int i;
    for (i = 0, offset = 0; i < count; ++i, offset += sizeof(EntityComponentView*)) {
        component = *reinterpret_cast<EntityComponentView**>(reinterpret_cast<char*>(entity->components) + offset);
        if (component->IsJpsComponent())
            static_cast<JPSComponentTimeView*>(component)->useDilatedTime = state;
    }
}

void JPSGeneralEntity_SetIsPaused(EntityTimeView* entity, bool state) {
    entity->paused = state;
    unsigned offset;
    EntityComponentView* component;
    int count = entity->count;
    int i;
    for (i = 0, offset = 0; i < count; ++i, offset += sizeof(EntityComponentView*)) {
        component = *reinterpret_cast<EntityComponentView**>(reinterpret_cast<char*>(entity->components) + offset);
        if (component->IsJpsComponent())
            static_cast<JPSComponentTimeView*>(component)->paused = state;
    }
}
}
#endif
