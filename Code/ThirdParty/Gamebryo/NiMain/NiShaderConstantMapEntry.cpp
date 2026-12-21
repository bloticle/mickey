class NiShaderAttributeDesc {
public:
    enum AttributeType {
        ATTRIB_TYPE_UNDEFINED   = 0x00,
        ATTRIB_TYPE_BOOL        = 0x01,
        ATTRIB_TYPE_STRING      = 0x02,
        ATTRIB_TYPE_UNSIGNEDINT = 0x03,
        ATTRIB_TYPE_FLOAT       = 0x04,
        ATTRIB_TYPE_POINT2      = 0x05,
        ATTRIB_TYPE_POINT3      = 0x06,
        ATTRIB_TYPE_POINT4      = 0x07,
        ATTRIB_TYPE_MATRIX3     = 0x08,
        ATTRIB_TYPE_MATRIX4     = 0x09,
        ATTRIB_TYPE_COLOR       = 0x0A,
        ATTRIB_TYPE_TEXTURE     = 0x0B,
        ATTRIB_TYPE_FLOAT8      = 0x0C,
        ATTRIB_TYPE_FLOAT12     = 0x0D,
        ATTRIB_TYPE_ARRAY       = 0x0E,
        ATTRIB_TYPE_COUNT
    };

    enum ObjectType {
        OT_UNDEFINED                     = 0,
        OT_EFFECT_GENERALLIGHT           = 1,
        OT_EFFECT_POINTLIGHT             = 2,
        OT_EFFECT_DIRECTIONALLIGHT       = 3,
        OT_EFFECT_SPOTLIGHT              = 4,
        OT_EFFECT_SHADOWPOINTLIGHT       = 5,
        OT_EFFECT_SHADOWDIRECTIONALLIGHT = 6,
        OT_EFFECT_SHADOWSPOTLIGHT        = 7,
        OT_EFFECT_ENVIRONMENTMAP         = 8,
        OT_EFFECT_PROJECTEDSHADOWMAP     = 9,
        OT_EFFECT_PROJECTEDLIGHTMAP      = 10,
        OT_EFFECT_FOGMAP                 = 11,
        OT_EFFECT_POINTSHADOWMAP         = 12,
        OT_EFFECT_DIRSHADOWMAP           = 13,
        OT_EFFECT_SPOTSHADOWMAP          = 14,
        OT_COUNT
    };
};

class NiShaderConstantMapEntry {
public:
    static void _SDMInit();
    static void InitializeAttribTable();
    static void InitializeObjectTable();

    static NiShaderAttributeDesc::AttributeType ms_aeAttribType[NiShaderAttributeDesc::ATTRIB_TYPE_COUNT];
    static unsigned char ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_COUNT];
    static bool ms_bAttribTableInitialized;

    static NiShaderAttributeDesc::ObjectType ms_aeObjectType[NiShaderAttributeDesc::OT_COUNT];
    static unsigned short ms_ausObjectFlags[NiShaderAttributeDesc::OT_COUNT];
    static bool ms_bObjectTableInitialized;
};

NiShaderAttributeDesc::AttributeType
    NiShaderConstantMapEntry::ms_aeAttribType[NiShaderAttributeDesc::ATTRIB_TYPE_COUNT];
unsigned char
    NiShaderConstantMapEntry::ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_COUNT];
bool NiShaderConstantMapEntry::ms_bAttribTableInitialized = false;

NiShaderAttributeDesc::ObjectType
    NiShaderConstantMapEntry::ms_aeObjectType[NiShaderAttributeDesc::OT_COUNT];
unsigned short
    NiShaderConstantMapEntry::ms_ausObjectFlags[NiShaderAttributeDesc::OT_COUNT];
bool NiShaderConstantMapEntry::ms_bObjectTableInitialized = false;

void NiShaderConstantMapEntry::_SDMInit()
{
    NiShaderConstantMapEntry::InitializeAttribTable();
    NiShaderConstantMapEntry::InitializeObjectTable();
}

void NiShaderConstantMapEntry::InitializeAttribTable()
{
    ms_aeAttribType[0x00] = NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    ms_aeAttribType[0x01] = NiShaderAttributeDesc::ATTRIB_TYPE_BOOL;
    ms_aeAttribType[0x02] = NiShaderAttributeDesc::ATTRIB_TYPE_STRING;
    ms_aeAttribType[0x03] = NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
    ms_aeAttribType[0x04] = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
    ms_aeAttribType[0x05] = NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
    ms_aeAttribType[0x06] = NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
    ms_aeAttribType[0x07] = NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    ms_aeAttribType[0x08] = NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
    ms_aeAttribType[0x09] = NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    ms_aeAttribType[0x0A] = NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
    ms_aeAttribType[0x0B] = NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE;
    ms_aeAttribType[0x0C] = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT8;
    ms_aeAttribType[0x0D] = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT12;
    ms_aeAttribType[0x0E] = NiShaderAttributeDesc::ATTRIB_TYPE_ARRAY;

    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED]   = 0x00;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_BOOL]        = 0x01;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_STRING]      = 0x02;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT] = 0x03;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT]       = 0x04;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_POINT2]      = 0x05;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_POINT3]      = 0x06;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_POINT4]      = 0x07;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3]     = 0x08;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4]     = 0x09;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_COLOR]       = 0x0A;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE]     = 0x0B;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT8]      = 0x0C;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT12]     = 0x0D;
    ms_aucAttribFlags[NiShaderAttributeDesc::ATTRIB_TYPE_ARRAY]       = 0x0E;

    ms_bAttribTableInitialized = true;
}

void NiShaderConstantMapEntry::InitializeObjectTable()
{
    ms_aeObjectType[0x00] = NiShaderAttributeDesc::OT_UNDEFINED;
    ms_aeObjectType[0x01] = NiShaderAttributeDesc::OT_EFFECT_GENERALLIGHT;
    ms_aeObjectType[0x02] = NiShaderAttributeDesc::OT_EFFECT_POINTLIGHT;
    ms_aeObjectType[0x03] = NiShaderAttributeDesc::OT_EFFECT_DIRECTIONALLIGHT;
    ms_aeObjectType[0x04] = NiShaderAttributeDesc::OT_EFFECT_SPOTLIGHT;
    ms_aeObjectType[0x05] = NiShaderAttributeDesc::OT_EFFECT_SHADOWPOINTLIGHT;
    ms_aeObjectType[0x06] = NiShaderAttributeDesc::OT_EFFECT_SHADOWDIRECTIONALLIGHT;
    ms_aeObjectType[0x07] = NiShaderAttributeDesc::OT_EFFECT_SHADOWSPOTLIGHT;
    ms_aeObjectType[0x08] = NiShaderAttributeDesc::OT_EFFECT_ENVIRONMENTMAP;
    ms_aeObjectType[0x09] = NiShaderAttributeDesc::OT_EFFECT_PROJECTEDSHADOWMAP;
    ms_aeObjectType[0x0A] = NiShaderAttributeDesc::OT_EFFECT_PROJECTEDLIGHTMAP;
    ms_aeObjectType[0x0B] = NiShaderAttributeDesc::OT_EFFECT_FOGMAP;
    ms_aeObjectType[0x0C] = NiShaderAttributeDesc::OT_EFFECT_POINTSHADOWMAP;
    ms_aeObjectType[0x0D] = NiShaderAttributeDesc::OT_EFFECT_DIRSHADOWMAP;
    ms_aeObjectType[0x0E] = NiShaderAttributeDesc::OT_EFFECT_SPOTSHADOWMAP;

    ms_ausObjectFlags[NiShaderAttributeDesc::OT_UNDEFINED]                     = 0x0000;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_GENERALLIGHT]           = 0x0100;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_POINTLIGHT]             = 0x0200;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_DIRECTIONALLIGHT]       = 0x0300;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_SPOTLIGHT]              = 0x0400;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_SHADOWPOINTLIGHT]       = 0x0500;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_SHADOWDIRECTIONALLIGHT] = 0x0600;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_SHADOWSPOTLIGHT]        = 0x0700;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_ENVIRONMENTMAP]         = 0x0800;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_PROJECTEDSHADOWMAP]     = 0x0900;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_PROJECTEDLIGHTMAP]      = 0x0A00;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_FOGMAP]                 = 0x0B00;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_POINTSHADOWMAP]         = 0x0C00;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_DIRSHADOWMAP]           = 0x0D00;
    ms_ausObjectFlags[NiShaderAttributeDesc::OT_EFFECT_SPOTSHADOWMAP]          = 0x0E00;

    ms_bObjectTableInitialized = true;
}
