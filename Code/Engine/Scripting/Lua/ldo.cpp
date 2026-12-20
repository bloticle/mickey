typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef int ptrdiff_t;

#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked
#define LUAI_MAXCALLS 20000

union GCObject;
struct TValue {
    union { GCObject* gc; void* p; double n; int b; } value;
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
struct UpVal {
    CommonHeader;
    StkId v;
};
struct lua_longjmp {
    lua_longjmp* previous;
    char b[0x190];
    volatile int status;
};
struct global_State {
    char pad00[0x58];
    int (*panic)(void*);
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
    UpVal* openupval;
    GCObject* gclist;
    lua_longjmp* errorJmp;
    ptrdiff_t errfunc;
};

#define G(L) ((L)->l_G)

extern "C" {
void luaD_reallocCI(lua_State*, int);
void luaF_close(lua_State*, StkId);
void luaD_seterrorobj(lua_State*, int, StkId);
void longjmp(void*, int);
void exit(int);
void restore_stack_limit(lua_State*);
void resetstack(lua_State*, int);

#ifdef RANGE_LdoLimits
#pragma dont_inline on
void restore_stack_limit(lua_State* L) {
    if (L->size_ci > LUAI_MAXCALLS) {
        int inuse = (int)(L->ci - L->base_ci);
        if (inuse + 1 < LUAI_MAXCALLS)
            luaD_reallocCI(L, LUAI_MAXCALLS);
    }
}

void resetstack(lua_State* L, int status) {
    L->ci = L->base_ci;
    L->base = L->ci->base;
    luaF_close(L, L->base);
    luaD_seterrorobj(L, status, L->base);
    L->nCcalls = L->baseCcalls;
    L->allowhook = 1;
    restore_stack_limit(L);
    L->errfunc = 0;
    L->errorJmp = 0;
}

void luaD_throw(lua_State* L, int errcode) {
    if (L->errorJmp) {
        L->errorJmp->status = errcode;
        longjmp(L->errorJmp->b, 1);
    }
    L->status = (lu_byte)errcode;
    if (G(L)->panic) {
        resetstack(L, errcode);
        G(L)->panic(L);
    }
    exit(1);
}
#endif

#ifdef RANGE_LdoCorrect
#pragma dont_inline on
void correctstack(lua_State* L, TValue* oldstack) {
    CallInfo* ci;
    UpVal* up;
    L->top = (L->top - oldstack) + L->stack;
    for (up = L->openupval; up != 0; up = (UpVal*)up->next)
        up->v = (up->v - oldstack) + L->stack;
    for (ci = L->base_ci; ci <= L->ci; ci++) {
        ci->top = (ci->top - oldstack) + L->stack;
        ci->base = (ci->base - oldstack) + L->stack;
        ci->func = (ci->func - oldstack) + L->stack;
    }
    L->base = (L->base - oldstack) + L->stack;
}
#endif

#define EXTRA_STACK 5
#define MAX_SIZET ((size_t)(~(size_t)0) - 2)
#define LUA_ERRERR 5
#define luaM_reallocvector(L, v, oldn, n, t) \
    ((v) = (t*)((size_t)((n) + 1) <= MAX_SIZET / sizeof(t) ? luaM_realloc_(L, v, (oldn) * sizeof(t), (n) * sizeof(t)) : luaM_toobig(L)))

void* luaM_realloc_(lua_State*, void*, size_t, size_t);
void* luaM_toobig(lua_State*);
void correctstack(lua_State*, TValue*);
void luaD_throw(lua_State*, int);
void luaG_runerror(lua_State*, const char*, ...);
void luaD_reallocstack(lua_State*, int);
extern const char ldoStrings[];

#ifdef RANGE_LdoGrow
#pragma dont_inline on
void luaD_reallocstack(lua_State* L, int newsize) {
    TValue* oldstack = L->stack;
    int realsize = newsize + 1 + EXTRA_STACK;
    luaM_reallocvector(L, L->stack, L->stacksize, realsize, TValue);
    L->stacksize = realsize;
    L->stack_last = L->stack + newsize;
    correctstack(L, oldstack);
}

void luaD_reallocCI(lua_State* L, int newsize) {
    CallInfo* oldci = L->base_ci;
    luaM_reallocvector(L, L->base_ci, L->size_ci, newsize, CallInfo);
    L->size_ci = newsize;
    L->ci = (L->ci - oldci) + L->base_ci;
    L->end_ci = L->base_ci + L->size_ci - 1;
}

void luaD_growstack(lua_State* L, int n) {
    if (n <= L->stacksize)
        luaD_reallocstack(L, 2 * L->stacksize);
    else
        luaD_reallocstack(L, L->stacksize + n);
}

CallInfo* growCI(lua_State* L) {
    if (L->size_ci > LUAI_MAXCALLS)
        luaD_throw(L, LUA_ERRERR);
    else {
        luaD_reallocCI(L, 2 * L->size_ci);
        if (L->size_ci > LUAI_MAXCALLS)
            luaG_runerror(L, ldoStrings + 0x2A);
    }
    return ++L->ci;
}
#endif

#define LUA_YIELD 1
#define LUAI_MAXCCALLS 200
int resume_error(lua_State*, const char*);
int luaD_rawrunprotected(lua_State*, void (*)(lua_State*, void*), void*);
void resume(lua_State*, void*);

#ifdef RANGE_LdoResume
#pragma dont_inline on
int lua_resume(lua_State* L, int nargs) {
    int status;
    if (L->status != LUA_YIELD && (L->status != 0 || L->ci != L->base_ci))
        return resume_error(L, ldoStrings + 0x51);
    if (L->nCcalls >= LUAI_MAXCCALLS)
        return resume_error(L, ldoStrings + 0x40);
    L->baseCcalls = ++L->nCcalls;
    status = luaD_rawrunprotected(L, resume, L->top - nargs);
    if (status != 0) {
        L->status = (lu_byte)status;
        luaD_seterrorobj(L, status, L->top);
        L->ci->top = L->top;
    } else {
        status = L->status;
    }
    --L->nCcalls;
    return status;
}

int lua_yield(lua_State* L, int nresults) {
    if (L->nCcalls > L->baseCcalls)
        luaG_runerror(L, ldoStrings + 0x77);
    L->base = L->top - nresults;
    L->status = LUA_YIELD;
    return -1;
}
#endif

#define LUA_TFUNCTION 6
#define restorestack(L, n) ((TValue*)((char*)(L)->stack + (n)))
#define savestack(L, p) ((char*)(p) - (char*)(L)->stack)
#define restoreci(L, n) ((CallInfo*)((char*)(L)->base_ci + (n)))
#define saveci(L, p) ((char*)(p) - (char*)(L)->base_ci)
#define setclvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TFUNCTION; }
#define incr_top(L) { if ((char*)(L)->stack_last - (char*)(L)->top <= (int)sizeof(TValue)) luaD_growstack(L, 1); (L)->top++; }

struct Proto {
    char pad00[0x48];
    lu_byte nups;
};
struct Closure {
    CommonHeader;
    lu_byte isC;
    lu_byte nupvalues;
    char pad08[0x10 - 0x08];
    Proto* p;
    void* upvals[1];
};
struct SParser {
    void* z;
    struct {
        char* buffer;
        size_t n;
        size_t buffsize;
    } buff;
    const char* name;
};

void luaD_growstack(lua_State*, int);
int luaZ_lookahead(void*);
void luaC_step(lua_State*);
Proto* luaU_undump(lua_State*, void*, void*, const char*);
Proto* luaY_parser(lua_State*, void*, void*, const char*);
Closure* luaF_newLclosure(lua_State*, int, void*);
void* luaF_newupval(lua_State*);
void luaM_free_buff(lua_State*, void*, size_t);
int luaD_pcall(lua_State*, void (*)(lua_State*, void*), void*, ptrdiff_t, ptrdiff_t);
void f_parser(lua_State*, void*);

#ifdef RANGE_LdoPcall
#pragma dont_inline on
int luaD_pcall(lua_State* L, void (*func)(lua_State*, void*), void* u,
               ptrdiff_t old_top, ptrdiff_t ef) {
    int status;
    unsigned short oldnCcalls = L->nCcalls;
    ptrdiff_t old_ci = saveci(L, L->ci);
    lu_byte old_allowhooks = L->allowhook;
    ptrdiff_t old_errfunc = L->errfunc;
    L->errfunc = ef;
    status = luaD_rawrunprotected(L, func, u);
    if (status != 0) {
        StkId oldtop = restorestack(L, old_top);
        luaF_close(L, oldtop);
        luaD_seterrorobj(L, status, oldtop);
        L->nCcalls = oldnCcalls;
        L->ci = restoreci(L, old_ci);
        L->base = L->ci->base;
        L->savedpc = L->ci->savedpc;
        L->allowhook = old_allowhooks;
        restore_stack_limit(L);
    }
    L->errfunc = old_errfunc;
    return status;
}
#endif

#ifdef RANGE_LdoParser
#pragma dont_inline on
void f_parser(lua_State* L, void* ud) {
    int i;
    Proto* tf;
    Closure* cl;
    SParser* p = (SParser*)ud;
    int c = luaZ_lookahead(p->z);
    if ((*(unsigned int*)((char*)G(L) + 0x44)) >= (*(unsigned int*)((char*)G(L) + 0x40)))
        luaC_step(L);
    void (*compilehook)(void*, const char*) = *(void (**)(void*, const char*))((char*)G(L) + 0x114);
    if (compilehook)
        compilehook(L, p->name);
    Proto* (*parser)(lua_State*, void*, void*, const char*) =
        (c == ldoStrings[0xAA]) ? luaU_undump : luaY_parser;
    tf = parser(L, p->z, &p->buff, p->name);
    cl = luaF_newLclosure(L, tf->nups, L->l_gt.value.gc);
    cl->p = tf;
    for (i = 0; i < tf->nups; i++)
        cl->upvals[i] = luaF_newupval(L);
    setclvalue(L, L->top, cl);
    incr_top(L);
}
#endif

#ifdef RANGE_LdoProtParser
#pragma dont_inline on
int luaD_protectedparser(lua_State* L, void* z, const char* name) {
    SParser p;
    int status;
    p.z = z;
    p.name = name;
    p.buff.buffer = 0;
    p.buff.buffsize = 0;
    status = luaD_pcall(L, f_parser, &p, savestack(L, L->top), L->errfunc);
    luaM_free_buff(L, &p.buff, 0);
    return status;
}
#endif
}
