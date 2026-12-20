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
}
