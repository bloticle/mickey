typedef unsigned long u32;

struct OSModuleHeader;
struct OSModuleInfo {
    u32 id;
    struct OSModuleHeader* next;
    struct OSModuleHeader* prev;
    u32 numSections;
    u32 sectionInfoOffset;
    u32 nameOffset;
    u32 nameSize;
    u32 version;
};

struct OSModuleQueue {
    struct OSModuleInfo* head;
    struct OSModuleInfo* tail;
};

struct OSModuleQueue __OSModuleInfoList : 0x800030C8;
const void* __OSStringTable : 0x800030D0;

void __OSModuleInit(void) {
    __OSModuleInfoList.tail = 0;
    __OSModuleInfoList.head = 0;
    __OSStringTable = 0;
}
