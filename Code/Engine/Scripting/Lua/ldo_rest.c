typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef int ptrdiff_t;
typedef unsigned int Instruction;
typedef double lua_Number;

#define CommonHeader struct GCObject* next; lu_byte tt; lu_byte marked

#define LUA_OK 0
#define LUA_YIELD 1
#define LUA_ERRRUN 2
#define LUA_ERRERR 5

#define LUA_TNIL 0
#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_TTABLE 5
#define LUA_TFUNCTION 6

#define LUA_HOOKCALL 0
#define LUA_HOOKRET 1
#define LUA_HOOKLINE 2
#define LUA_HOOKCOUNT 3
#define LUA_HOOKTAILRET 4

#define LUA_MASKCALL (1 << LUA_HOOKCALL)
#define LUA_MASKRET (1 << LUA_HOOKRET)

#define LUA_MINSTACK 20
#define LUAI_MAXCCALLS 200
#define VARARG_NEEDSARG 4
#define TM_CALL 16

#define PCRLUA 0
#define PCRC 1
#define PCRYIELD 2

struct GCObject;
typedef union {
    struct GCObject* gc;
    void* p;
    lua_Number n;
    int b;
} Value;

typedef struct TValue {
    Value value;
    int tt;
} TValue;
typedef TValue* StkId;

typedef struct TString {
    CommonHeader;
    lu_byte reserved;
    unsigned int hash;
    size_t len;
} TString;

typedef struct Table Table;

typedef struct Proto {
    CommonHeader;
    char pad06[0x0C - 0x06];
    Instruction* code;
    char pad10[0x48 - 0x10];
    lu_byte nups;
    lu_byte numparams;
    lu_byte is_vararg;
    lu_byte maxstacksize;
} Proto;

typedef struct lua_State lua_State;
typedef int (*lua_CFunction)(lua_State* L);

typedef struct Closure {
    CommonHeader;
    lu_byte isC;
    lu_byte nupvalues;
    char pad08[0x10 - 0x08];
    union {
        Proto* p;
        lua_CFunction f;
    } u;
} Closure;

typedef struct CallInfo {
    StkId base;
    StkId func;
    StkId top;
    const Instruction* savedpc;
    int nresults;
    int tailcalls;
} CallInfo;

typedef struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int linedefined;
    int lastlinedefined;
    char short_src[60];
    int i_ci;
} lua_Debug;

typedef void (*lua_Hook)(lua_State* L, lua_Debug* ar);

typedef struct global_State {
    char pad00[0x40];
    unsigned int GCthreshold;
    unsigned int totalbytes;
} global_State;

struct lua_State {
    CommonHeader;
    lu_byte status;
    StkId top;
    StkId base;
    global_State* l_G;
    CallInfo* ci;
    const Instruction* savedpc;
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
    lua_Hook hook;
    TValue l_gt;
    TValue env;
    void* openupval;
    struct GCObject* gclist;
    void* errorJmp;
    ptrdiff_t errfunc;
};

#define G(L) ((L)->l_G)
#define savestack(L, p) ((char*)(p) - (char*)(L)->stack)
#define restorestack(L, n) ((TValue*)((char*)(L)->stack + (n)))
#define ttisfunction(o) ((o)->tt == LUA_TFUNCTION)
#define clvalue(o) ((Closure*)((o)->value.gc))
#define curr_func(L) (clvalue((L)->ci->func))
#define setnilvalue(obj) ((obj)->tt = LUA_TNIL)
#define setnvalue(obj, x) { TValue* i_o = (obj); i_o->value.n = (x); i_o->tt = LUA_TNUMBER; }
#define setsvalue2s(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (struct GCObject*)(x); i_o->tt = LUA_TSTRING; }
#define sethvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (struct GCObject*)(x); i_o->tt = LUA_TTABLE; }
#define setobj(L, obj1, obj2) \
    { const TValue* o2 = (obj2); TValue* o1 = (obj1); \
      o1->value = o2->value; o1->tt = o2->tt; }
#define setobjs2s setobj
#define setobj2t setobj
#define inc_ci(L) ((L)->ci == (L)->end_ci ? growCI(L) : ++(L)->ci)
#define luaD_checkstack(L, n) { if ((char*)(L)->stack_last - (char*)(L)->top <= (n) * (int)sizeof(TValue)) luaD_growstack(L, n); }
#define incr_top(L) { luaD_checkstack(L, 1); (L)->top++; }
#define luaC_checkGC(L) { if (G(L)->totalbytes >= G(L)->GCthreshold) luaC_step(L); }

extern const char ldoStrings[];
void luaG_typeerror(lua_State*, const TValue*, const char*);
void luaG_runerror(lua_State*, const char*, ...);
void luaD_throw(lua_State*, int);
void luaD_growstack(lua_State*, int);
CallInfo* growCI(lua_State*);
void luaC_step(lua_State*);
TString* luaS_newlstr(lua_State*, const char*, size_t);
Table* luaH_new(lua_State*, int, int);
TValue* luaH_setnum(lua_State*, Table*, int);
TValue* luaH_setstr(lua_State*, Table*, TString*);
const TValue* luaT_gettmbyobj(lua_State*, const TValue*, int);
void luaV_execute(lua_State*, int);
size_t strlen(const char*);

void luaD_callhook(lua_State* L, int event, int line);
StkId adjust_varargs(lua_State* L, Proto* p, int actual);
StkId tryfuncTM(lua_State* L, StkId func);
int luaD_precall(lua_State* L, StkId func, int nresults);
StkId callrethooks(lua_State* L, StkId firstResult);
int luaD_poscall(lua_State* L, StkId firstResult);
void luaD_call(lua_State* L, StkId func, int nResults);
void resume(lua_State* L, void* ud);
int resume_error(lua_State* L, const char* msg);

#pragma dont_inline on
void luaD_callhook(lua_State* L, int event, int line) {
    lua_Hook hook = L->hook;
    if (hook && L->allowhook) {
        ptrdiff_t top = savestack(L, L->top);
        ptrdiff_t ci_top = savestack(L, L->ci->top);
        lua_Debug ar;
        ar.event = event;
        ar.currentline = line;
        if (event == LUA_HOOKTAILRET)
            ar.i_ci = 0;
        else
            ar.i_ci = (int)(L->ci - L->base_ci);
        luaD_checkstack(L, LUA_MINSTACK);
        L->ci->top = L->top + LUA_MINSTACK;
        L->allowhook = 0;
        (*hook)(L, &ar);
        L->allowhook = 1;
        L->ci->top = restorestack(L, ci_top);
        L->top = restorestack(L, top);
    }
}

StkId adjust_varargs(lua_State* L, Proto* p, int actual) {
    int i;
    int nfixargs = p->numparams;
    Table* htab = 0;
    StkId base, fixed;
    for (; actual < nfixargs; ++actual)
        setnilvalue(L->top++);
    if (p->is_vararg & VARARG_NEEDSARG) {
        int nvar = actual - nfixargs;
        luaC_checkGC(L);
        htab = luaH_new(L, nvar, 1);
        for (i = 0; i < nvar; i++)
            setobj2t(L, luaH_setnum(L, htab, i + 1), L->top - nvar + i);
        setnvalue(luaH_setstr(L, htab, luaS_newlstr(L, ldoStrings + 0x39, 1)), (lua_Number)nvar);
    }
    fixed = L->top - actual;
    base = L->top;
    for (i = 0; i < nfixargs; i++) {
        setobjs2s(L, L->top++, fixed + i);
        setnilvalue(fixed + i);
    }
    if (htab) {
        sethvalue(L, L->top++, htab);
    }
    return base;
}

StkId tryfuncTM(lua_State* L, StkId func) {
    const TValue* tm = luaT_gettmbyobj(L, func, TM_CALL);
    StkId p;
    ptrdiff_t funcr = savestack(L, func);
    if (!ttisfunction(tm))
        luaG_typeerror(L, func, ldoStrings + 0x3b);
    for (p = L->top; p > func; p--)
        setobjs2s(L, p, p - 1);
    incr_top(L);
    func = restorestack(L, funcr);
    setobj(L, func, tm);
    return func;
}

int luaD_precall(lua_State* L, StkId func, int nresults) {
    Closure* cl;
    ptrdiff_t funcr;
    if (!ttisfunction(func))
        func = tryfuncTM(L, func);
    funcr = savestack(L, func);
    cl = clvalue(func);
    L->ci->savedpc = L->savedpc;
    if (!cl->isC) {
        CallInfo* ci;
        StkId st, base;
        Proto* p = cl->u.p;
        luaD_checkstack(L, p->maxstacksize);
        func = restorestack(L, funcr);
        if (!p->is_vararg) {
            base = func + 1;
            if (L->top > base + p->numparams)
                L->top = base + p->numparams;
        } else {
            int nargs = (int)(L->top - func) - 1;
            base = adjust_varargs(L, p, nargs);
            func = restorestack(L, funcr);
        }
        ci = inc_ci(L);
        ci->func = func;
        L->base = ci->base = base;
        ci->top = L->base + p->maxstacksize;
        L->savedpc = p->code;
        ci->tailcalls = 0;
        ci->nresults = nresults;
        for (st = L->top; st < ci->top; st++)
            setnilvalue(st);
        L->top = ci->top;
        if (L->hookmask & LUA_MASKCALL) {
            L->savedpc++;
            luaD_callhook(L, LUA_HOOKCALL, -1);
            L->savedpc--;
        }
        return PCRLUA;
    } else {
        CallInfo* ci;
        int n;
        luaD_checkstack(L, LUA_MINSTACK);
        ci = inc_ci(L);
        ci->func = restorestack(L, funcr);
        L->base = ci->base = ci->func + 1;
        ci->top = L->top + LUA_MINSTACK;
        ci->nresults = nresults;
        if (L->hookmask & LUA_MASKCALL)
            luaD_callhook(L, LUA_HOOKCALL, -1);
        n = (*curr_func(L)->u.f)(L);
        if (n < 0)
            return PCRYIELD;
        else {
            luaD_poscall(L, L->top - n);
            return PCRC;
        }
    }
}

StkId callrethooks(lua_State* L, StkId firstResult) {
    ptrdiff_t fr = savestack(L, firstResult);
    luaD_callhook(L, LUA_HOOKRET, -1);
    if (!curr_func(L)->isC) {
        while ((L->hookmask & LUA_MASKRET) && L->ci->tailcalls--)
            luaD_callhook(L, LUA_HOOKTAILRET, -1);
    }
    return restorestack(L, fr);
}

int luaD_poscall(lua_State* L, StkId firstResult) {
    StkId res;
    int wanted, i;
    CallInfo* ci;
    if (L->hookmask & LUA_MASKRET)
        firstResult = callrethooks(L, firstResult);
    ci = L->ci--;
    res = ci->func;
    wanted = ci->nresults;
    L->base = (ci - 1)->base;
    L->savedpc = (ci - 1)->savedpc;
    for (i = wanted; i != 0 && firstResult < L->top; i--)
        setobjs2s(L, res++, firstResult++);
    while (i-- > 0)
        setnilvalue(res++);
    L->top = res;
    return (wanted - (-1));
}

void luaD_call(lua_State* L, StkId func, int nResults) {
    if (++L->nCcalls >= LUAI_MAXCCALLS) {
        if (L->nCcalls == LUAI_MAXCCALLS)
            luaG_runerror(L, ldoStrings + 0x40);
        else if (L->nCcalls >= (LUAI_MAXCCALLS + (LUAI_MAXCCALLS >> 3)))
            luaD_throw(L, LUA_ERRERR);
    }
    if (luaD_precall(L, func, nResults) == PCRLUA)
        luaV_execute(L, 1);
    L->nCcalls--;
    luaC_checkGC(L);
}

void resume(lua_State* L, void* ud) {
    StkId firstArg = (StkId)ud;
    CallInfo* ci = L->ci;
    if (L->status == 0) {
        if (luaD_precall(L, firstArg - 1, -1) != PCRLUA)
            return;
    } else {
        L->status = 0;
        if (clvalue(ci->func)->isC) {
            if (luaD_poscall(L, firstArg))
                L->top = L->ci->top;
        } else {
            L->base = ci->base;
        }
    }
    luaV_execute(L, (int)(L->ci - L->base_ci));
}

int resume_error(lua_State* L, const char* msg) {
    L->top = L->ci->base;
    setsvalue2s(L, L->top, luaS_newlstr(L, msg, strlen(msg)));
    incr_top(L);
    return LUA_ERRRUN;
}
