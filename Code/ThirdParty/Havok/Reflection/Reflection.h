#pragma once

// Compact reflection records for the Wii build. A member offset is relative
// to the serialized class. The subtype describes elements or the pointee.
namespace Reflection {
enum Type {
    TypeVoid = 0,
    TypeBool = 1,
    TypeChar = 2,
    TypeInt8 = 3,
    TypeUint8 = 4,
    TypeInt16 = 5,
    TypeUint16 = 6,
    TypeInt32 = 7,
    TypeUint32 = 8,
    TypeInt64 = 9,
    TypeUint64 = 10,
    TypeReal = 11,
    TypeVector4 = 12,
    TypeQuaternion = 13,
    TypeMatrix3 = 14,
    TypeRotation = 15,
    TypeQsTransform = 16,
    TypeMatrix4 = 17,
    TypeTransform = 18,
    TypeZero = 19,
    TypePointer = 20,
    TypeFunctionPointer = 21,
    TypeArray = 22,
    TypeInplaceArray = 23,
    TypeEnum = 24,
    TypeStruct = 25,
    TypeSimpleArray = 26,
    TypeHomogeneousArray = 27,
    TypeVariant = 28,
    TypeCString = 29,
    TypeUlong = 30,
    TypeFlags = 31,
    TypeHalf = 32,
    TypeStringPtr = 33,
    TypeRelArray = 34,
};

enum MemberFlags {
    None = 0,
    Align8 = 128,
    Align16 = 256,
    NotOwned = 512,
    SerializeIgnored = 1024
};

struct Class;
struct Attributes;
struct EnumItem {
    int value;
    const char* name;
};
struct ClassEnum {
    const char* name;
    const EnumItem* items;
    int count;
    const Attributes* attributes;
    unsigned flags;
};
struct ClassMember {
    const char* name;
    const Class* objectClass;
    const ClassEnum* enumeration;
    unsigned char type, subtype;
    unsigned short arraySize, flags, offset;
    const Attributes* attributes;
};
}
