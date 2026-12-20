typedef unsigned int u32;
typedef unsigned char u8;
typedef int s32;

static void* __OSArenaLo = (void*)-1;
static void* s_mem2ArenaLo = (void*)-1;
static void* s_mem2ArenaHi;
static void* __OSArenaHi;

void* OSGetMEM1ArenaHi(void) {
    return __OSArenaHi;
}

void* OSGetMEM2ArenaHi(void) {
    return s_mem2ArenaHi;
}

void* OSGetArenaHi(void) {
    return __OSArenaHi;
}

void* OSGetMEM1ArenaLo(void) {
    return __OSArenaLo;
}

void* OSGetMEM2ArenaLo(void) {
    return s_mem2ArenaLo;
}

void* OSGetArenaLo(void) {
    return __OSArenaLo;
}

void OSSetMEM1ArenaHi(void* newHi) {
    __OSArenaHi = newHi;
}

void OSSetMEM2ArenaHi(void* newHi) {
    s_mem2ArenaHi = newHi;
}

void OSSetArenaHi(void* newHi) {
    __OSArenaHi = newHi;
}

void OSSetMEM1ArenaLo(void* newLo) {
    __OSArenaLo = newLo;
}

void OSSetMEM2ArenaLo(void* newLo) {
    s_mem2ArenaLo = newLo;
}

void OSSetArenaLo(void* newLo) {
    __OSArenaLo = newLo;
}

void* OSAllocFromMEM1ArenaLo(u32 size, u32 align) {
    void* ptr;
    u8* arenaLo;

    ptr = OSGetMEM1ArenaLo();
    arenaLo = ptr = (void*)(((u32)ptr + align - 1) & ~(align - 1));
    arenaLo += size;
    arenaLo = (u8*)(((u32)arenaLo + align - 1) & ~(align - 1));
    OSSetMEM1ArenaLo(arenaLo);
    return ptr;
}

void* OSAllocFromMEM2ArenaLo(u32 size, u32 align) {
    void* ptr;
    u8* arenaLo;

    ptr = OSGetMEM2ArenaLo();
    arenaLo = ptr = (void*)(((u32)ptr + align - 1) & ~(align - 1));
    arenaLo += size;
    arenaLo = (u8*)(((u32)arenaLo + align - 1) & ~(align - 1));
    OSSetMEM2ArenaLo(arenaLo);
    return ptr;
}
