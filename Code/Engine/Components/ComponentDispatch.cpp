// Common MouseTrap component layout. Via methods receive the secondary
// interface at object + 8. Hook suffixes are offsets from the primary table.
// Method erases the signature for address storage only.
typedef void (*Method)();

struct DispatchHeader {
    const void* typeInfo;
    int adjustment;
};

template<unsigned Count> struct AdditionalInterface {
    DispatchHeader header;
    Method methods[Count];
};

#define SECONDARY(F) \
    F(ViaAddReference) F(ViaRemoveReference) F(ViaGetInterfaceType) \
    F(ViaGetClassName) F(ViaGetTemplateID) F(ViaSetTemplateID) \
    F(ViaGetName) F(ViaSetName) F(ViaIsAnimated) \
    F(ViaInitialize) F(ViaUpdate) F(ViaBuildVisibleSet) \
    F(ViaGetPropertyNames) F(ViaCanResetProperty) F(ViaResetProperty) \
    F(ViaMakePropertyUnique) F(ViaSupportsAddition) F(ViaAddProperty) \
    F(ViaMakeCollection) F(ViaRemoveProperty) F(ViaGetDisplayName) \
    F(ViaSetDisplayName) F(ViaGetPrimitiveType) F(ViaSetPrimitiveType) \
    F(ViaGetSemanticType) F(ViaSetSemanticType) F(ViaGetDescription) \
    F(ViaSetDescription) F(ViaGetCategory) F(ViaIsPropertyReadOnly) \
    F(ViaIsPropertyUnique) F(ViaIsPropertySerializable) F(ViaIsPropertyInheritable) \
    F(ViaIsExternalAssetPath) F(ViaGetElementCount) F(ViaSetElementCount) \
    F(ViaIsCollection) F(ViaReadFloat) F(ViaReadBool) \
    F(ViaReadInt) F(ViaReadUnsigned) F(ViaReadShort) \
    F(ViaReadUShort) F(ViaReadName) F(ViaReadPoint2) \
    F(ViaReadPoint3) F(ViaReadRotation) F(ViaReadMatrix) \
    F(ViaReadColor) F(ViaReadColorA) F(ViaReadObject) \
    F(ViaReadEntity) F(ViaReadPointer) F(ViaWriteFloat) \
    F(ViaWriteBool) F(ViaWriteInt) F(ViaWriteUnsigned) \
    F(ViaWriteShort) F(ViaWriteUShort) F(ViaWriteName) \
    F(ViaWritePoint2) F(ViaWritePoint3) F(ViaWriteRotation) \
    F(ViaWriteMatrix) F(ViaWriteColor) F(ViaWriteColorA) \
    F(ViaWriteObject) F(ViaWriteEntity) F(ViaWritePointer) \
    F(ViaSetSourceFilename) F(Hook130) F(Hook134) \
    F(Hook138) F(Hook13C) F(Hook140) \
    F(Hook144) F(Hook148) F(Hook14C) \
    F(Hook150) F(Hook154) F(Hook158) \
    F(Hook15C) F(ViaDestroy) F(Hook164) \
    F(Hook168) F(Hook16C) F(Hook170) \
    F(Hook174) F(Hook178) F(Hook17C) \
    F(ViaComponentPath) F(Hook184) F(Hook188) \
    F(Hook18C) F(Hook190) F(Hook194) \
    F(Hook198) F(Hook19C)

#define COMPONENT(F) \
    F(Hook1A0) F(Hook1A4) F(Hook1A8) \
    F(Hook1AC) F(Hook1B0) F(Hook1B4) \
    F(Hook1B8) F(Hook1BC) F(Hook1C0) \
    F(Hook1C4) F(Hook1C8) F(Hook1CC) \
    F(Hook1D0) F(Hook1D4) F(Hook1D8) \
    F(SetTemplateID) F(GetTemplateID) F(AddReference) \
    F(RemoveReference) F(GetClassName) F(GetName) \
    F(SetName) F(Initialize) F(Update) \
    F(Hook200) F(BuildVisibleSet) F(GetPropertyNames) \
    F(CanResetProperty) F(ResetProperty) F(MakePropertyUnique) \
    F(SupportsAddition) F(AddProperty) F(Hook220) \
    F(MakeCollection) F(RemoveProperty) F(GetDisplayName) \
    F(SetDisplayName) F(GetPrimitiveType) F(SetPrimitiveType) \
    F(GetSemanticType) F(SetSemanticType) F(GetDescription) \
    F(SetDescription) F(GetCategory) F(IsPropertyReadOnly) \
    F(IsPropertyUnique) F(IsPropertySerializable) F(IsPropertyInheritable) \
    F(IsExternalAssetPath) F(GetElementCount) F(SetElementCount) \
    F(IsCollection) F(ReadFloat) F(ReadBool) \
    F(ReadInt) F(ReadUnsigned) F(ReadShort) \
    F(ReadUShort) F(ReadName) F(ReadPoint2) \
    F(ReadPoint3) F(ReadRotation) F(ReadMatrix) \
    F(ReadColor) F(ReadColorA) F(ReadObject) \
    F(ReadEntity) F(ReadPointer) F(WriteFloat) \
    F(WriteBool) F(WriteInt) F(WriteUnsigned) \
    F(WriteShort) F(WriteUShort) F(WriteName) \
    F(WritePoint2) F(WritePoint3) F(WriteRotation) \
    F(WriteMatrix) F(WriteColor) F(WriteColorA) \
    F(WriteObject) F(WriteEntity) F(WritePointer) \
    F(Hook2F0) F(Hook2F4) F(Hook2F8) \
    F(Hook2FC) F(Hook300) F(GetFastLookupID) \
    F(GetPropertyDescCount) F(GetPropertyDescription) F(CreateWithContext) \
    F(Hook314)


#define FIELD(name) Method name;
#define ADDRESS(name) Bind_##name,

#ifdef NEIGHBOR
// A neighboring table can share the same aligned link range. Its methods
// are known, but the owning type has not yet been established.
struct NeighborDispatch {
    DispatchHeader header;
#ifdef EXTRA_COUNT
    Method extra[EXTRA_COUNT];
#endif
#ifdef FIRST_COUNT
    AdditionalInterface<FIRST_COUNT> first;
#endif
#ifdef SECOND_COUNT
    AdditionalInterface<SECOND_COUNT> second;
#endif
};
extern "C" {
NeighborDispatch componentTable = {
    {0, 0},
#else
struct ComponentDispatch {
    DispatchHeader primary;
    Method Destroy;
    Method DeleteThis;
    DispatchHeader secondary;
    SECONDARY(FIELD)
    COMPONENT(FIELD)
#ifdef EXTRA_COUNT
    Method extra[EXTRA_COUNT];
#endif
#ifdef FIRST_COUNT
    AdditionalInterface<FIRST_COUNT> first;
#endif
#ifdef SECOND_COUNT
    AdditionalInterface<SECOND_COUNT> second;
#endif
#ifdef TRAILING_PADDING
    unsigned padding;
#endif
};

extern "C" {
ComponentDispatch componentTable = {
    {0, 0}, Bind_Destroy, Bind_DeleteThis,
    {0, 0},
    SECONDARY(ADDRESS)
    COMPONENT(ADDRESS)
#endif
#ifdef EXTRA_COUNT
    {EXTRA_METHODS},
#endif
#ifdef FIRST_COUNT
    {{0, 0}, {FIRST_METHODS}},
#endif
#ifdef SECOND_COUNT
    {{0, 0}, {SECOND_METHODS}},
#endif
#ifdef TRAILING_PADDING
    0,
#endif
};
}
