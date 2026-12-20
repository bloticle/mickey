#include "Scripting/ScriptContext.h"
#include "Entities/EntityProperties.h"

extern "C" {
extern int expectedArgs;
extern const float zero;
extern const Name floatType, boolType, intType, unsignedType, shortType, ushortType;
extern const Name stringType, entityType;
extern const Name point2Type, point3Type, rotationType, colorType, colorAType;
void PopVector(ScriptArgs*, ScriptVector&);
void PushVector(ScriptArgs*, const ScriptVector&);
PropertyQuad* MakeRotation(PropertyQuad*, float, float, float, float);
void PushUnsigned(ScriptArgs*, unsigned);
void PushString(ScriptArgs*, const char*);
void PushFloat(ScriptArgs*, float);
}

inline EntityProperties* ReadTarget(ScriptArgs& args, Name& property, Handle& owner) {
    PopName(&args, property);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    return static_cast<EntityProperties*>(entity);
}

inline void CheckPropertyArgs(ScriptArgs& args, int required) {
    if (Count(&args) != required && Count(&args) != required + 1)
        ScriptError(&args, "Wrong number of arguments");
}

inline void ReadIndex(ScriptArgs& args, int& index, int count) {
    if (Count(&args) == count) PopInt(&args, index);
    else index = 0;
}

inline int Finish(ScriptArgs& args, Name& property, int results) {
    ReleaseName(&property);
    ReleaseArgs(&args, -1);
    return results;
}

inline int Finish(ScriptArgs& args, Name& property, Name& type, int results) {
    ReleaseName(&type);
    return Finish(args, property, results);
}

extern "C" {

#ifdef RANGE_Script_GetPropertyFloat
int Script_GetPropertyFloat(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 2);
    Handle owner;
    Name property = {emptyName};
    int index;
    ReadIndex(args, index, 3);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == floatType.text) {
        float value = zero;
        entity->ReadFloat(property, value, index);
        PushFloat(&args, value);
        return Finish(args, property, type, 1);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_GetPropertyBool
int Script_GetPropertyBool(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 2);
    Handle owner;
    Name property = {emptyName};
    int index;
    ReadIndex(args, index, 3);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == boolType.text) {
        bool value;
        entity->ReadBool(property, value, index);
        PushBool(&args, value);
        return Finish(args, property, type, 1);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_GetPropertyInt
int Script_GetPropertyInt(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 2);
    Handle owner;
    Name property = {emptyName};
    int index;
    ReadIndex(args, index, 3);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == intType.text) {
        int value;
        entity->ReadInt(property, value, index);
        PushInt(&args, value);
        return Finish(args, property, type, 1);
    }
    if (type.text == unsignedType.text) {
        unsigned value;
        entity->ReadUnsigned(property, value, index);
        PushInt(&args, value);
        return Finish(args, property, type, 1);
    }
    if (type.text == shortType.text) {
        short value;
        entity->ReadShort(property, value, index);
        PushInt(&args, value);
        return Finish(args, property, type, 1);
    }
    if (type.text == ushortType.text) {
        unsigned short value;
        entity->ReadUShort(property, value, index);
        PushInt(&args, value);
        return Finish(args, property, type, 1);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_GetPropertyString
int Script_GetPropertyString(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 2);
    Handle owner;
    Name property = {emptyName};
    int index;
    ReadIndex(args, index, 3);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == stringType.text) {
        Name value = {emptyName};
        entity->ReadString(property, value, index);
        PushString(&args, value.text);
        ReleaseName(&value);
        return Finish(args, property, type, 1);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_GetPropertyEntity
int Script_GetPropertyEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 2);
    Handle owner;
    Name property = {emptyName};
    int index;
    ReadIndex(args, index, 3);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == entityType.text) {
        EntityView* value = 0;
        Handle result;
        if (entity->ReadEntity(property, value, index))
            result = HandleFor(value);
        PushHandle(&args, result);
        return Finish(args, property, type, 1);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_GetElementCount
int Script_GetElementCount(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "GetElementCount", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name property = {emptyName};
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        PushInt(&args, 0);
        return Finish(args, property, 1);
    }
    unsigned count = 0;
    entity->GetElementCount(property, count);
    PushUnsigned(&args, count);
    return Finish(args, property, 1);
}
#endif

#ifdef RANGE_Script_SetPropertyFloat
int Script_SetPropertyFloat(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 3);
    Handle owner;
    Name property = {emptyName};
    float value;
    int index;
    ReadIndex(args, index, 4);
    PopFloat(&args, value);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == floatType.text) {
        entity->WriteFloat(property, value, index);
    } else {
        return Finish(args, property, type, 0);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_SetPropertyBool
int Script_SetPropertyBool(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 3);
    Handle owner;
    Name property = {emptyName};
    int index;
    ReadIndex(args, index, 4);
    bool value;
    PopBool(&args, value);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == boolType.text) {
        entity->WriteBool(property, value, index);
    } else {
        return Finish(args, property, type, 0);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_SetPropertyInt
int Script_SetPropertyInt(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 3);
    Handle owner;
    Name property = {emptyName};
    int value;
    int index;
    ReadIndex(args, index, 4);
    PopInt(&args, value);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == intType.text) {
        entity->WriteInt(property, value, index);
    } else if (type.text == unsignedType.text) {
        entity->WriteUnsigned(property, value, index);
    } else if (type.text == shortType.text) {
        entity->WriteShort(property, value, index);
    } else if (type.text == ushortType.text) {
        entity->WriteUShort(property, value, index);
    } else {
        return Finish(args, property, type, 0);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_SetPropertyString
int Script_SetPropertyString(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 3);
    Handle owner;
    Name property = {emptyName};
    Name value = {emptyName};
    int index;
    ReadIndex(args, index, 4);
    PopName(&args, value);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        ReleaseName(&value);
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        ReleaseName(&type);
        ReleaseName(&value);
        return Finish(args, property, 0);
    }
    if (type.text == stringType.text) {
        entity->WriteString(property, value, index);
    } else {
        ReleaseName(&type);
        ReleaseName(&value);
        return Finish(args, property, 0);
    }
    ReleaseName(&type);
    ReleaseName(&value);
    return Finish(args, property, 0);
}
#endif

#ifdef RANGE_Script_SetPropertyEntity
int Script_SetPropertyEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 3);
    Handle owner;
    Name property = {emptyName};
    Handle value;
    int index;
    ReadIndex(args, index, 4);
    PopHandle(&args, value);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) {
        return Finish(args, property, 0);
    }
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type)) {
        return Finish(args, property, type, 0);
    }
    if (type.text == entityType.text) {
        World* registry = world;
        EntityView* target = value.id == 0 ? 0 : Resolve(registry, value);
        entity->WriteEntity(property, target, index);
    } else {
        return Finish(args, property, type, 0);
    }
    return Finish(args, property, type, 0);
}
#endif

#ifdef RANGE_Script_SetElementCount
int Script_SetElementCount(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "SetElementCount", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name property = {emptyName};
    int count;
    PopInt(&args, count);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) return Finish(args, property, 0);
    unsigned result;
    entity->SetElementCount(property, count, result);
    return Finish(args, property, 0);
}
#endif

}

inline void SetComponents(PropertyPair& result, float x, float y) {
    result.x = x;
    result.y = y;
}

inline void SetComponents(PropertyTriple& result, float x, float y, float z) {
    result.x = x;
    result.y = y;
    result.z = z;
}

inline void SetComponents(PropertyQuad& result, float x, float y, float z, float w) {
    result.x = x;
    result.y = y;
    result.z = z;
    result.w = w;
}

extern "C" {
#ifdef RANGE_Script_SetPropertyVector
int Script_SetPropertyVector(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 3);
    Handle owner;
    Name property = {emptyName};
    int index;
    ReadIndex(args, index, 4);
    ScriptVector value;
    PopVector(&args, value);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) return Finish(args, property, 0);
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type))
        return Finish(args, property, type, 0);
    if (type.text == point2Type.text) {
        PropertyPair converted;
        SetComponents(converted, value.x, value.y);
        entity->WritePoint2(property, converted, index);
    } else if (type.text == point3Type.text) {
        PropertyTriple converted;
        SetComponents(converted, value.x, value.y, value.z);
        entity->WritePoint3(property, converted, index);
    } else if (type.text == rotationType.text) {
        PropertyQuad rotation;
        entity->WriteRotation(property, *MakeRotation(&rotation, value.x, value.y, value.z, value.w), index);
    } else if (type.text == colorType.text) {
        PropertyTriple converted;
        SetComponents(converted, value.x, value.y, value.z);
        entity->WriteColor(property, converted, index);
    } else if (type.text == colorAType.text) {
        PropertyQuad converted;
        SetComponents(converted, value.x, value.y, value.z, value.w);
        entity->WriteColorA(property, converted, index);
    } else {
        return Finish(args, property, type, 0);
    }
    return Finish(args, property, type, 0);
}
#endif

// The Wii code packs each result with paired-single operations.
#ifdef DRAFT_Script_GetPropertyVector
int Script_GetPropertyVector(ScriptState* state) {
    ScriptArgs args = {state};
    CheckPropertyArgs(args, 2);
    Handle owner;
    Name property = {emptyName};
    int index;
    ReadIndex(args, index, 3);
    EntityProperties* entity = ReadTarget(args, property, owner);
    if (!entity) return Finish(args, property, 0);
    Name type = {Intern("")};
    if (!entity->GetPropertyType(property, type))
        return Finish(args, property, type, 0);
    if (type.text == point2Type.text) {
        PropertyPair value;
        entity->ReadPoint2(property, value, index);
        ScriptVector result = {value.x, value.y, zero, zero};
        PushVector(&args, result);
        return Finish(args, property, type, 1);
    }
    if (type.text == point3Type.text) {
        PropertyTriple value;
        entity->ReadPoint3(property, value, index);
        ScriptVector result = {value.x, value.y, value.z, zero};
        PushVector(&args, result);
        return Finish(args, property, type, 1);
    }
    if (type.text == rotationType.text) {
        PropertyQuad value;
        entity->ReadRotation(property, value, index);
        ScriptVector result = {value.y, value.z, value.w, value.x};
        PushVector(&args, result);
        return Finish(args, property, type, 1);
    }
    if (type.text == colorType.text) {
        PropertyTriple value = {zero, zero, zero};
        entity->ReadColor(property, value, index);
        ScriptVector result = {value.x, value.y, value.z, zero};
        PushVector(&args, result);
        return Finish(args, property, type, 1);
    }
    if (type.text == colorAType.text) {
        PropertyQuad value = {zero, zero, zero, zero};
        entity->ReadColorA(property, value, index);
        ScriptVector result = {value.x, value.y, value.z, value.w};
        PushVector(&args, result);
        return Finish(args, property, type, 1);
    }
    return Finish(args, property, type, 0);
}
#endif
}
