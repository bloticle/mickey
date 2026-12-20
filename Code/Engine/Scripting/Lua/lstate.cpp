typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef unsigned int lu_int32;
typedef int ptrdiff_t;

#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked
#define LUA_TTABLE 5
#define BASIC_STACK_SIZE 40
#define EXTRA_STACK 5
#define BASIC_CI_SIZE 8
#define MINSTRTABSIZE 32
#define LUA_MINSTACK 20

union GCObject;
struct Table;
struct lua_State;

struct TValue {
    union {
        GCObject* gc;
        void* p;
        double n;
        int b;
    } value;
    int tt;
};

typedef TValue* StkId;

struct CallInfo {
    StkId base;
    StkId func;
    StkId top;
    const unsigned int* savedpc;
    int nresults;
    int tailcalls;
};

struct stringtable {
    GCObject** hash;
    lu_int32 nuse;
    int size;
};

struct global_State {
    stringtable strt;
    void* (*frealloc)(void*, void*, size_t, size_t, const char*, int);
    void* ud;
    lu_byte currentwhite;
    lu_byte gcstate;
    char pad14[0x34 - 0x16];
    int sweepstrgc_pad;
    char pad38[0x40 - 0x38];
    unsigned int GCthreshold;
    unsigned int totalbytes;
    unsigned int estimate;
    unsigned int gcdept;
    int gcpause;
    int gcstepmul;
    int (*panic)(lua_State*);
    TValue l_registry;
    lua_State* mainthread;
};

struct lua_State {
    CommonHeader;
    lu_byte status;
    StkId top;
    StkId base;
    global_State* l_G;
    CallInfo* ci;
    const unsigned int* savedpc;
    StkId stack_last;
    StkId stack;
    CallInfo* end_ci;
    CallInfo* base_ci;
    int stacksize;
    int size_ci;
    unsigned short nCcalls;
    unsigned short baseCcalls;
    lu_byte hookmask;
    lu_byte allowhook;
    int basehookcount;
    int hookcount;
    void* hook;
    TValue l_gt;
    TValue env;
    GCObject* openupval;
    GCObject* gclist;
    void* errorJmp;
    ptrdiff_t errfunc;
};

struct GCheader { CommonHeader; };
union GCObject { GCheader gch; lua_State th; };

#define G(L) ((L)->l_G)
#define gt(L) (&(L)->l_gt)
#define registry(L) (&G(L)->l_registry)
#define setnilvalue(obj) ((obj)->tt = 0)
#define sethvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TTABLE; }
#define luaS_fix(s) ((s)->gch.marked |= (1 << 5))
#define luaM_newvector(L, n, t) ((t*)luaM_realloc_(L, 0, 0, (n) * sizeof(t)))
#define luaM_freearray(L, b, n, t) luaM_realloc_(L, (b), (n) * sizeof(t), 0)
#define luaM_freemem(L, b, s) luaM_realloc_(L, (b), (s), 0)

extern "C" {
extern const char lstateStrings[];
void* luaM_realloc_(lua_State*, void*, size_t, size_t);
Table* luaH_new(lua_State*, int, int);
void luaS_resize(lua_State*, int);
void luaT_init(lua_State*);
void luaX_init(lua_State*);
GCObject* luaS_newlstr(lua_State*, const char*, size_t);
void luaF_close(lua_State*, StkId);
void luaC_freeall(lua_State*);
void luaM_free_buff(lua_State*, void*, size_t);
void luaC_separateudata(lua_State*, int);
int luaD_rawrunprotected(lua_State*, void (*)(lua_State*, void*), void*);
void luaC_callGCTM(lua_State*);
void stack_init(lua_State*, lua_State*);
void freestack(lua_State*, lua_State*);
void preinit_state(lua_State*, global_State*);
void close_state(lua_State*);
void callallgcTM(lua_State*, void*);

#ifdef RANGE_LstateStart
#pragma dont_inline on
void stack_init(lua_State* L1, lua_State* L) {
    L1->base_ci = luaM_newvector(L, BASIC_CI_SIZE, CallInfo);
    L1->ci = L1->base_ci;
    L1->size_ci = BASIC_CI_SIZE;
    L1->end_ci = L1->base_ci + L1->size_ci - 1;
    L1->stack = luaM_newvector(L, BASIC_STACK_SIZE + EXTRA_STACK, TValue);
    L1->stacksize = BASIC_STACK_SIZE + EXTRA_STACK;
    L1->top = L1->stack;
    L1->stack_last = L1->stack + (L1->stacksize - EXTRA_STACK) - 1;
    L1->ci->func = L1->top;
    setnilvalue(L1->top++);
    L1->base = L1->ci->base = L1->top;
    L1->ci->top = L1->top + LUA_MINSTACK;
}

void freestack(lua_State* L, lua_State* L1) {
    luaM_freearray(L, L1->base_ci, L1->size_ci, CallInfo);
    luaM_freearray(L, L1->stack, L1->stacksize, TValue);
}

void f_luaopen(lua_State* L, void* ud) {
    global_State* g = G(L);
    (void)ud;
    stack_init(L, L);
    sethvalue(L, gt(L), luaH_new(L, 0, 2));
    sethvalue(L, registry(L), luaH_new(L, 0, 2));
    luaS_resize(L, MINSTRTABSIZE);
    luaT_init(L);
    luaX_init(L);
    luaS_fix(luaS_newlstr(L, lstateStrings + 0, 17));
    g->GCthreshold = 4 * g->totalbytes;
}

void preinit_state(lua_State* L, global_State* g) {
    G(L) = g;
    L->stack = 0;
    L->stacksize = 0;
    L->errorJmp = 0;
    L->hook = 0;
    L->hookmask = 0;
    L->basehookcount = 0;
    L->allowhook = 1;
    L->hookcount = L->basehookcount;
    L->openupval = 0;
    L->size_ci = 0;
    L->nCcalls = L->baseCcalls = 0;
    L->status = 0;
    L->base_ci = L->ci = 0;
    L->savedpc = 0;
    L->errfunc = 0;
    setnilvalue(gt(L));
}

void close_state(lua_State* L) {
    global_State* g = G(L);
    luaF_close(L, L->stack);
    luaC_freeall(L);
    luaM_freearray(L, G(L)->strt.hash, G(L)->strt.size, GCObject*);
    luaM_free_buff(L, &g->sweepstrgc_pad, 0);
    freestack(L, L);
    (*g->frealloc)(g->ud, L, 0x198, 0, lstateStrings + 0x12, 0);
}
#endif

#ifdef RANGE_LstateFree
#pragma dont_inline on
void luaE_freethread(lua_State* L, lua_State* L1) {
    luaF_close(L1, L1->stack);
    freestack(L, L1);
    luaM_freemem(L, L1, 0x80);
}
#endif

#ifdef RANGE_LstateClose
#pragma dont_inline on
void callallgcTM(lua_State* L, void* ud) {
    (void)ud;
    luaC_callGCTM(L);
}

void lua_close(lua_State* L) {
    L = G(L)->mainthread;
    luaF_close(L, L->stack);
    luaC_separateudata(L, 1);
    L->errfunc = 0;
    do {
        L->ci = L->base_ci;
        L->base = L->top = L->ci->base;
        L->nCcalls = L->baseCcalls = 0;
    } while (luaD_rawrunprotected(L, callallgcTM, 0) != 0);
    close_state(L);
}
#endif
}
