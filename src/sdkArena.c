void *__OSArenaLo_806FCD30 = (void *)-1;
void *s_mem2ArenaLo_806FCD34 = (void *)-1;
static void *s_mem2ArenaHi;
static void *__OSArenaHi;

void *OSGetMEM1ArenaHi(void) { return __OSArenaHi; }
void *OSGetMEM2ArenaHi(void) { return s_mem2ArenaHi; }
void *OSGetArenaHi(void) { return __OSArenaHi; }
void *OSGetMEM1ArenaLo(void) { return __OSArenaLo_806FCD30; }
void *OSGetMEM2ArenaLo(void) { return s_mem2ArenaLo_806FCD34; }
void *OSGetArenaLo(void) { return __OSArenaLo_806FCD30; }
void OSSetMEM1ArenaHi(void *p) { __OSArenaHi = p; }
void OSSetMEM2ArenaHi(void *p) { s_mem2ArenaHi = p; }
void OSSetArenaHi(void *p) { __OSArenaHi = p; }
void OSSetMEM1ArenaLo(void *p) { __OSArenaLo_806FCD30 = p; }
void OSSetMEM2ArenaLo(void *p) { s_mem2ArenaLo_806FCD34 = p; }
void OSSetArenaLo(void *p) { __OSArenaLo_806FCD30 = p; }
