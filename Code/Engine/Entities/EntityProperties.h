#pragma once
#include "Components/ComponentProperties.h"
#include "Entities/EntityHandle.h"

// Entity property slots differ from the component property interface.
struct NamedEntity : Unresolved<0x10, 0x20, EntityView> {
    virtual ReturnedName GetName() = 0;
};
struct PropertyTarget : Unresolved<0x24, 0x60, NamedEntity> {
    virtual unsigned char GetPropertyType(const Name&, Name&) = 0;
};
struct EntityArrays : Unresolved<0x64, 0x90, PropertyTarget> {
    virtual bool GetElementCount(const Name&, unsigned&) = 0;
    virtual bool SetElementCount(const Name&, int, unsigned&) = 0;
};
struct EntityReader : Unresolved<0x98, 0x9C, EntityArrays> {
    virtual bool ReadFloat(const Name&, float&, int) = 0;
    virtual bool ReadBool(const Name&, bool&, int) = 0;
    virtual bool ReadInt(const Name&, int&, int) = 0;
    virtual bool ReadUnsigned(const Name&, unsigned&, int) = 0;
    virtual bool ReadShort(const Name&, short&, int) = 0;
    virtual bool ReadUShort(const Name&, unsigned short&, int) = 0;
    virtual bool ReadString(const Name&, Name&, int) = 0;
    virtual bool ReadPoint2(const Name&, PropertyPair&, int) = 0;
    virtual bool ReadPoint3(const Name&, PropertyTriple&, int) = 0;
    virtual bool ReadRotation(const Name&, PropertyQuad&, int) = 0;
};
struct ReadColors : Unresolved<0xC4, 0xC8, EntityReader> {
    virtual bool ReadColor(const Name&, PropertyTriple&, int) = 0;
    virtual bool ReadColorA(const Name&, PropertyQuad&, int) = 0;
};
struct EntityReferenceReader : Unresolved<0xD0, 0xD4, ReadColors> {
    virtual unsigned char ReadEntity(const Name&, EntityView*&, int) = 0;
};
struct EntityWriter : Unresolved<0xD8, 0xDC, EntityReferenceReader> {
    virtual bool WriteFloat(const Name&, float, int) = 0;
    virtual bool WriteBool(const Name&, bool, int) = 0;
    virtual bool WriteInt(const Name&, int, int) = 0;
    virtual bool WriteUnsigned(const Name&, unsigned, int) = 0;
    virtual bool WriteShort(const Name&, short, int) = 0;
    virtual bool WriteUShort(const Name&, unsigned short, int) = 0;
    virtual bool WriteString(const Name&, const Name&, int) = 0;
    virtual bool WritePoint2(const Name&, const PropertyPair&, int) = 0;
    virtual bool WritePoint3(const Name&, const PropertyTriple&, int) = 0;
    virtual bool WriteRotation(const Name&, const PropertyQuad&, int) = 0;
};
struct WriteColors : Unresolved<0x104, 0x108, EntityWriter> {
    virtual bool WriteColor(const Name&, const PropertyTriple&, int) = 0;
    virtual bool WriteColorA(const Name&, const PropertyQuad&, int) = 0;
};
struct EntityProperties : Unresolved<0x110, 0x114, WriteColors> {
    virtual bool WriteEntity(const Name&, EntityView*, int) = 0;
};
