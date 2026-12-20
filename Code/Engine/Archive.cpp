// SEME4Q REL 1 .text [0x25DF74, 0x25E284). See docs/Archive.md.
// Partial layout of MouseTrap::Archive. An open single chunk may lack a header.
struct Archive {
    unsigned char* header;
    unsigned char* buffer;
    unsigned int offset;
    unsigned int capacity;
    unsigned char loading;
};

extern "C" {
#pragma dont_inline on
int Archive_IsOpen(const Archive* archive) {
    return archive->buffer != 0;
}
int Archive_IsLoading(const Archive* archive) {
    int result = 0;
    if (Archive_IsOpen(archive) && archive->loading == 1)
        result = 1;
    return result;
}
int Archive_IsSaving(const Archive* archive) {
    int result = 0;
    if (Archive_IsOpen(archive) && archive->loading == 0)
        result = 1;
    return result;
}

void Archive_KeepLowFlagBits(Archive* archive) {
    for (int i = 0; i < 128; ++i)
        archive->header[0x158 + i] &= 1;
}

unsigned char* Archive_GetHeaderRegion010(const Archive* archive) { return archive->header + 0x010; }
unsigned char* Archive_GetFlagBytes(const Archive* archive) { return archive->header + 0x158; }
unsigned char* Archive_GetHeaderRegion2C5(const Archive* archive) { return archive->header + 0x2C5; }
unsigned char* Archive_GetHeaderRegion310(const Archive* archive) { return archive->header + 0x310; }
unsigned char* Archive_GetHeaderRegion2CE(const Archive* archive) { return archive->header + 0x2CE; }
unsigned char* Archive_GetHeaderRegion1D8(const Archive* archive) { return archive->header + 0x1D8; }
unsigned char* Archive_GetHeaderRegion298(const Archive* archive) { return archive->header + 0x298; }
unsigned char* Archive_GetHeaderRegion2B4(const Archive* archive) { return archive->header + 0x2B4; }
unsigned char* Archive_GetHeader(const Archive* archive) { return archive->header; }

unsigned int Archive_GetSize(const Archive* archive) {
    if (Archive_IsOpen(archive)) {
        if (Archive_IsLoading(archive))
            return archive->capacity;
        return archive->offset;
    }
    return 0;
}

// The next group passes a payload, byte count and alignment.
struct NiPoint3;
struct NiMatrix3;
struct FixedStringView { const char* data; };
unsigned int FixedString_Length(const FixedStringView*);
void Archive_WriteData(Archive*, unsigned int, const void*, unsigned int, unsigned int);
void Archive_WriteWord(Archive* archive, unsigned int key, unsigned int value) {
    Archive_WriteData(archive, key, &value, sizeof(value), 4);
}
void Archive_WriteFloat(Archive* archive, unsigned int key, float value) {
    Archive_WriteData(archive, key, &value, sizeof(value), 4);
}
void Archive_WriteFixedString(Archive* archive, unsigned int key, const FixedStringView* value) {
    Archive_WriteData(archive, key, value->data, FixedString_Length(value) + 1, 1);
}
void Archive_WritePoint3(Archive* archive, unsigned int key, const NiPoint3* value) {
    Archive_WriteData(archive, key, value, 12, 4);
}
void Archive_WriteMatrix3(Archive* archive, unsigned int key, const NiMatrix3* value) {
    Archive_WriteData(archive, key, value, 36, 4);
}
}
