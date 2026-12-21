typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef u32 OSModuleID;
typedef struct OSModuleLink OSModuleLink;
typedef struct OSModuleInfo OSModuleInfo;
typedef struct OSModuleHeader OSModuleHeader;
typedef struct OSSectionInfo OSSectionInfo;
typedef struct OSImportInfo OSImportInfo;
typedef struct OSRel OSRel;

struct OSModuleLink {
    OSModuleInfo* next;
    OSModuleInfo* prev;
};

struct OSModuleInfo {
    OSModuleID id;
    OSModuleLink link;
    u32 numSections;
    u32 sectionInfoOffset;
    u32 nameOffset;
    u32 nameSize;
    u32 version;
};

struct OSModuleHeader {
    OSModuleInfo info;
    u32 bssSize;
    u32 relOffset;
    u32 impOffset;
    u32 impSize;
    u8 prologSection;
    u8 epilogSection;
    u8 unresolvedSection;
    u8 bssSection;
    u32 prolog;
    u32 epilog;
    u32 unresolved;
    u32 align;
    u32 bssAlign;
    u32 fixSize;
};

struct OSSectionInfo {
    u32 offset;
    u32 size;
};

struct OSImportInfo {
    OSModuleID id;
    u32 offset;
};

struct OSRel {
    u16 offset;
    u8 type;
    u8 section;
    u32 addend;
};

#define OS_SECTIONINFO_OFFSET(offset) ((offset) & ~1)
#define OS_SECTIONINFO_EXEC(offset)   ((offset) & 1)

#define R_PPC_NONE            0
#define R_PPC_ADDR32          1
#define R_PPC_ADDR24          2
#define R_PPC_ADDR16          3
#define R_PPC_ADDR16_LO       4
#define R_PPC_ADDR16_HI       5
#define R_PPC_ADDR16_HA       6
#define R_PPC_ADDR14          7
#define R_PPC_ADDR14_BRTAKEN  8
#define R_PPC_ADDR14_BRNTAKEN 9
#define R_PPC_REL24           10
#define R_PPC_REL14           11
#define R_PPC_REL14_BRTAKEN   12
#define R_PPC_REL14_BRNTAKEN  13
#define R_DOLPHIN_NOP         201
#define R_DOLPHIN_SECTION     202
#define R_DOLPHIN_END         203

#define __OSModuleInfoList_head (*(OSModuleInfo**)0x800030C8)
#define __OSModuleInfoList_tail (*(OSModuleInfo**)0x800030CC)
#define __OSStringTable         (*(const void**)0x800030D0)

#define OSGetSectionInfo(module) ((OSSectionInfo*)((module)->sectionInfoOffset))

extern void DCFlushRange(void* addr, u32 nBytes);
extern void ICInvalidateRange(void* addr, u32 nBytes);
extern void OSReport(const char* msg, ...);
extern void* memset(void* dst, int val, u32 n);
extern void OSNotifyLink(void);
extern void OSNotifyUnlink(void);
extern void __OSNotifyLink(OSModuleInfo* a, OSModuleInfo* b);

void OSSetStringTable(const void* stringTable) {
    __OSStringTable = stringTable;
}

static BOOL Relocate(OSModuleHeader* newModule, OSModuleHeader* module) {
    OSModuleID idNew;
    OSImportInfo* imp;
    OSRel* rel;
    OSSectionInfo* si;
    OSSectionInfo* siFlush;
    u32* p;
    u32 offset;
    u32 x;

    idNew = newModule ? newModule->info.id : 0;
    for (imp = (OSImportInfo*)module->impOffset;
         imp < (OSImportInfo*)(module->impOffset + module->impSize);
         imp++) {
        if (imp->id == idNew) {
            goto Found;
        }
    }
    return FALSE;

Found:
    __OSNotifyLink((OSModuleInfo*)newModule, (OSModuleInfo*)module);

    siFlush = 0;
    for (rel = (OSRel*)imp->offset; rel->type != R_DOLPHIN_END; rel++) {
        (u8*)p += rel->offset;
        if (idNew != 0) {
            si = &OSGetSectionInfo((OSModuleInfo*)newModule)[rel->section];
            offset = OS_SECTIONINFO_OFFSET(si->offset);
        } else {
            offset = 0;
        }

        switch (rel->type) {
        case R_PPC_NONE:
            break;
        case R_PPC_ADDR32:
            x = offset + rel->addend;
            *p = x;
            break;
        case R_PPC_ADDR24:
            x = offset + rel->addend;
            *p = (*p & ~0x03FFFFFC) | (x & 0x03FFFFFC);
            break;
        case R_PPC_ADDR16:
            x = offset + rel->addend;
            *(u16*)p = (u16)(x & 0xFFFF);
            break;
        case R_PPC_ADDR16_LO:
            x = offset + rel->addend;
            *(u16*)p = (u16)(x & 0xFFFF);
            break;
        case R_PPC_ADDR16_HI:
            x = offset + rel->addend;
            *(u16*)p = (u16)((x >> 16) & 0xFFFF);
            break;
        case R_PPC_ADDR16_HA:
            x = offset + rel->addend;
            *(u16*)p = (u16)(((x >> 16) + ((x & 0x8000) ? 1 : 0)) & 0xFFFF);
            break;
        case R_PPC_ADDR14:
        case R_PPC_ADDR14_BRTAKEN:
        case R_PPC_ADDR14_BRNTAKEN:
            x = offset + rel->addend;
            *p = (*p & ~0x0000FFFC) | (x & 0x0000FFFC);
            break;
        case R_PPC_REL24:
            x = (offset + rel->addend) - (u32)p;
            *p = (*p & ~0x03FFFFFC) | (x & 0x03FFFFFC);
            break;
        case R_PPC_REL14:
        case R_PPC_REL14_BRTAKEN:
        case R_PPC_REL14_BRNTAKEN:
            x = (offset + rel->addend) - (u32)p;
            *p = (*p & ~0x0000FFFC) | (x & 0x0000FFFC);
            break;
        case R_DOLPHIN_NOP:
            break;
        case R_DOLPHIN_SECTION:
            si = &OSGetSectionInfo((OSModuleInfo*)module)[rel->section];
            p = (u32*)OS_SECTIONINFO_OFFSET(si->offset);
            if (siFlush != 0) {
                offset = OS_SECTIONINFO_OFFSET(siFlush->offset);
                DCFlushRange((void*)offset, siFlush->size);
                ICInvalidateRange((void*)offset, siFlush->size);
            }
            siFlush = OS_SECTIONINFO_EXEC(si->offset) ? si : 0;
            break;
        default:
            OSReport("OSLink: unknown relocation type %3d\n", rel->type);
            break;
        }
    }

    if (siFlush != 0) {
        offset = OS_SECTIONINFO_OFFSET(siFlush->offset);
        DCFlushRange((void*)offset, siFlush->size);
        ICInvalidateRange((void*)offset, siFlush->size);
    }

    __OSNotifyLink((OSModuleInfo*)newModule, (OSModuleInfo*)module);
    return TRUE;
}

static BOOL Link(OSModuleInfo* newModule, void* bss, BOOL fixed) {
    u32 i;
    OSSectionInfo* si;
    OSModuleHeader* moduleHeader;
    OSModuleInfo* moduleInfo;
    OSImportInfo* imp;

    moduleHeader = (OSModuleHeader*)newModule;
    moduleHeader->bssSection = 0;

    if (newModule->version > 3 ||
        (newModule->version >= 2 &&
         ((moduleHeader->align != 0 && (u32)newModule % moduleHeader->align != 0) ||
          (moduleHeader->bssAlign != 0 && (u32)bss % moduleHeader->bssAlign != 0)))) {
        return FALSE;
    }

    {
        OSModuleInfo* prev = __OSModuleInfoList_tail;
        if (prev == 0) {
            __OSModuleInfoList_head = newModule;
        } else {
            prev->link.next = newModule;
        }
        newModule->link.prev = prev;
        newModule->link.next = 0;
        __OSModuleInfoList_tail = newModule;
    }

    newModule->sectionInfoOffset += (u32)newModule;
    moduleHeader->relOffset += (u32)newModule;
    moduleHeader->impOffset += (u32)newModule;
    if (newModule->version >= 3) {
        moduleHeader->fixSize += (u32)newModule;
    }

    for (i = 1; i < newModule->numSections; i++) {
        si = &OSGetSectionInfo(newModule)[i];
        if (si->offset != 0) {
            si->offset += (u32)newModule;
        } else if (si->size != 0) {
            moduleHeader->bssSection = (u8)i;
            si->offset = (u32)bss;
        }
    }

    for (imp = (OSImportInfo*)moduleHeader->impOffset;
         imp < (OSImportInfo*)(moduleHeader->impOffset + moduleHeader->impSize);
         imp++) {
        imp->offset += (u32)newModule;
    }

    if (moduleHeader->prologSection != 0) {
        moduleHeader->prolog += OS_SECTIONINFO_OFFSET(OSGetSectionInfo(newModule)[moduleHeader->prologSection].offset);
    }
    if (moduleHeader->epilogSection != 0) {
        moduleHeader->epilog += OS_SECTIONINFO_OFFSET(OSGetSectionInfo(newModule)[moduleHeader->epilogSection].offset);
    }
    if (moduleHeader->unresolvedSection != 0) {
        moduleHeader->unresolved += OS_SECTIONINFO_OFFSET(OSGetSectionInfo(newModule)[moduleHeader->unresolvedSection].offset);
    }

    if (__OSStringTable != 0) {
        newModule->nameOffset += (u32)__OSStringTable;
    }

    Relocate(0, moduleHeader);

    for (moduleInfo = __OSModuleInfoList_head; moduleInfo != 0; moduleInfo = moduleInfo->link.next) {
        Relocate(moduleHeader, (OSModuleHeader*)moduleInfo);
        if (moduleInfo != newModule) {
            Relocate((OSModuleHeader*)moduleInfo, moduleHeader);
        }
    }

    if (fixed) {
        for (imp = (OSImportInfo*)moduleHeader->impOffset;
             imp < (OSImportInfo*)(moduleHeader->impOffset + moduleHeader->impSize);
             imp++) {
            if (imp->id == 0 || imp->id == newModule->id) {
                moduleHeader->impSize = (u32)imp - moduleHeader->impOffset;
                break;
            }
        }
    }

    memset(bss, 0, moduleHeader->bssSize);
    ((void (*)(OSModuleInfo*))__OSNotifyLink)(newModule);
    return TRUE;
}

BOOL OSLink(OSModuleInfo* newModule, void* bss) {
    return Link(newModule, bss, FALSE);
}

BOOL OSLinkFixed(OSModuleInfo* newModule, void* bss) {
    if (newModule->version == 3) {
        return Link(newModule, bss, TRUE);
    }
    return FALSE;
}

static BOOL Undo(OSModuleHeader* newModule, OSModuleHeader* module) {
    OSModuleID idNew;
    OSImportInfo* imp;
    OSRel* rel;
    OSSectionInfo* si;
    OSSectionInfo* siFlush;
    u32* p;
    u32 offset;
    u32 x;

    idNew = newModule->info.id;
    for (imp = (OSImportInfo*)module->impOffset;
         imp < (OSImportInfo*)(module->impOffset + module->impSize);
         imp++) {
        if (imp->id == idNew) {
            goto Found;
        }
    }
    return FALSE;

Found:
    __OSNotifyLink((OSModuleInfo*)newModule, (OSModuleInfo*)module);

    siFlush = 0;
    for (rel = (OSRel*)imp->offset; rel->type != R_DOLPHIN_END; rel++) {
        (u8*)p += rel->offset;
        offset = rel->section * sizeof(OSSectionInfo);
        x = 0;

        switch (rel->type) {
        case R_PPC_NONE:
            break;
        case R_PPC_ADDR32:
            *p = 0;
            break;
        case R_PPC_ADDR24:
            *p = *p & ~0x03FFFFFC;
            break;
        case R_PPC_ADDR16:
            *(u16*)p = 0;
            break;
        case R_PPC_ADDR16_LO:
            *(u16*)p = 0;
            break;
        case R_PPC_ADDR16_HI:
            *(u16*)p = 0;
            break;
        case R_PPC_ADDR16_HA:
            *(u16*)p = 0;
            break;
        case R_PPC_ADDR14:
        case R_PPC_ADDR14_BRTAKEN:
        case R_PPC_ADDR14_BRNTAKEN:
            *p = *p & ~0x0000FFFC;
            break;
        case R_PPC_REL24:
            if (module->unresolvedSection != 0) {
                x = module->unresolved - (u32)p;
            }
            *p = (*p & ~0x03FFFFFC) | (x & 0x03FFFFFC);
            break;
        case R_PPC_REL14:
        case R_PPC_REL14_BRTAKEN:
        case R_PPC_REL14_BRNTAKEN:
            *p = *p & ~0x0000FFFC;
            break;
        case R_DOLPHIN_NOP:
            break;
        case R_DOLPHIN_SECTION:
            si = (OSSectionInfo*)(module->info.sectionInfoOffset + offset);
            p = (u32*)OS_SECTIONINFO_OFFSET(si->offset);
            if (siFlush != 0) {
                u32 flushOff = OS_SECTIONINFO_OFFSET(siFlush->offset);
                DCFlushRange((void*)flushOff, siFlush->size);
                ICInvalidateRange((void*)flushOff, siFlush->size);
            }
            siFlush = OS_SECTIONINFO_EXEC(si->offset) ? si : 0;
            break;
        default:
            OSReport("OSUnlink: unknown relocation type %3d\n", rel->type);
            break;
        }
    }

    if (siFlush != 0) {
        offset = OS_SECTIONINFO_OFFSET(siFlush->offset);
        DCFlushRange((void*)offset, siFlush->size);
        ICInvalidateRange((void*)offset, siFlush->size);
    }

    __OSNotifyLink((OSModuleInfo*)newModule, (OSModuleInfo*)module);
    return TRUE;
}

BOOL OSUnlink(OSModuleInfo* oldModule) {
    OSModuleHeader* moduleHeader;
    OSModuleInfo* moduleInfo;
    u32 i;
    OSSectionInfo* si;
    OSImportInfo* imp;

    moduleHeader = (OSModuleHeader*)oldModule;

    {
        OSModuleInfo* next = oldModule->link.next;
        OSModuleInfo* prev = oldModule->link.prev;
        if (next == 0) {
            __OSModuleInfoList_tail = prev;
        } else {
            next->link.prev = prev;
        }
        if (prev == 0) {
            __OSModuleInfoList_head = next;
        } else {
            prev->link.next = next;
        }
    }

    for (moduleInfo = __OSModuleInfoList_head; moduleInfo != 0; moduleInfo = moduleInfo->link.next) {
        Undo(moduleHeader, (OSModuleHeader*)moduleInfo);
    }

    ((void (*)(OSModuleInfo*))__OSNotifyLink)(oldModule);

    if (__OSStringTable != 0) {
        oldModule->nameOffset -= (u32)__OSStringTable;
    }

    if (moduleHeader->prologSection != 0) {
        moduleHeader->prolog -= OS_SECTIONINFO_OFFSET(OSGetSectionInfo(oldModule)[moduleHeader->prologSection].offset);
    }
    if (moduleHeader->epilogSection != 0) {
        moduleHeader->epilog -= OS_SECTIONINFO_OFFSET(OSGetSectionInfo(oldModule)[moduleHeader->epilogSection].offset);
    }
    if (moduleHeader->unresolvedSection != 0) {
        moduleHeader->unresolved -= OS_SECTIONINFO_OFFSET(OSGetSectionInfo(oldModule)[moduleHeader->unresolvedSection].offset);
    }

    for (imp = (OSImportInfo*)moduleHeader->impOffset;
         imp < (OSImportInfo*)(moduleHeader->impOffset + moduleHeader->impSize);
         imp++) {
        imp->offset -= (u32)oldModule;
    }

    for (i = 1; i < oldModule->numSections; i++) {
        si = &OSGetSectionInfo(oldModule)[i];
        if (i == moduleHeader->bssSection) {
            moduleHeader->bssSection = 0;
            si->offset = 0;
        } else if (si->offset != 0) {
            si->offset -= (u32)oldModule;
        }
    }

    moduleHeader->relOffset -= (u32)oldModule;
    moduleHeader->impOffset -= (u32)oldModule;
    oldModule->sectionInfoOffset -= (u32)oldModule;

    return TRUE;
}
