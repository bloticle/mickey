typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufSize;
    u8 padding[14];
    u32 rvlMagic;
    u32 gcMagic;
} DVDDiskID;

extern int strncmp(const char* s1, const char* s2, u32 n);

BOOL DVDCompareDiskID(const DVDDiskID* id1, const DVDDiskID* id2) {
    if (id1->gameName[0] && id2->gameName[0] &&
        strncmp(id1->gameName, id2->gameName, 4)) {
        return FALSE;
    }

    if (!id1->company[0] || !id2->company[0] ||
        strncmp(id1->company, id2->company, 2)) {
        return FALSE;
    }

    if ((id1->diskNumber != 0xff) && (id2->diskNumber != 0xff) &&
        (id1->diskNumber != id2->diskNumber)) {
        return FALSE;
    }

    if ((id1->gameVersion != 0xff) && (id2->gameVersion != 0xff) &&
        (id1->gameVersion != id2->gameVersion)) {
        return FALSE;
    }

    return TRUE;
}
