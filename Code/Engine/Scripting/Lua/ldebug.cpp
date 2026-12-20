typedef unsigned char lu_byte;
#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked
#define LUA_TFUNCTION 6

union GCObject;
struct Proto;
struct CClosure {
    CommonHeader;
    lu_byte isC;
    lu_byte nupvalues;
};
struct LClosure {
    CommonHeader;
    lu_byte isC;
    lu_byte nupvalues;
    char pad[0x10 - 0x08];
    Proto* p;
};
union Closure {
    CClosure c;
    LClosure l;
};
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
struct lua_State {
    CommonHeader;
    lu_byte status;
    StkId top;
    StkId base;
    void* l_G;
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
    void (*hook)(lua_State*, void*);
};
struct lua_Debug {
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
};

#define ttype(o) ((o)->tt)
#define clvalue(o) ((Closure*)((o)->value.gc))
#define isLfunction(o) (ttype(o) == LUA_TFUNCTION && !clvalue(o)->c.isC)
#define ci_func(ci) (clvalue((ci)->func))
#define f_isLua(ci) (!ci_func(ci)->c.isC)
#define cast_int(i) ((int)(i))

extern "C" {
extern const char ldebugStrings[];
int currentpc(lua_State*, CallInfo*);
const char* luaF_getlocalname(const Proto*, int, int);
void luaA_pushobject(lua_State*, const TValue*);
Proto* getluaproto(CallInfo*);
const char* findlocal(lua_State*, CallInfo*, int);

#ifdef RANGE_LdebugStart
#pragma dont_inline on
int lua_sethook(lua_State* L, void (*func)(lua_State*, void*), int mask, int count) {
    if (func == 0 || mask == 0) {
        mask = 0;
        func = 0;
    }
    L->hook = func;
    L->basehookcount = count;
    L->hookcount = L->basehookcount;
    L->hookmask = (lu_byte)mask;
    return 1;
}

void (*lua_gethook(lua_State* L))(lua_State*, void*) {
    return L->hook;
}

int lua_gethookmask(lua_State* L) {
    return L->hookmask;
}

int lua_gethookcount(lua_State* L) {
    return L->basehookcount;
}

int lua_getstack(lua_State* L, int level, lua_Debug* ar) {
    int status;
    CallInfo* ci;
    for (ci = L->ci; level > 0 && ci > L->base_ci; ci--) {
        level--;
        if (f_isLua(ci))
            level -= ci->tailcalls;
    }
    if (level == 0 && ci > L->base_ci) {
        status = 1;
        ar->i_ci = cast_int(ci - L->base_ci);
    } else if (level < 0) {
        status = 1;
        ar->i_ci = 0;
    } else {
        status = 0;
    }
    return status;
}

Proto* getluaproto(CallInfo* ci) {
    return isLfunction(ci->func) ? ci_func(ci)->l.p : 0;
}

const char* findlocal(lua_State* L, CallInfo* ci, int n) {
    const char* name;
    Proto* fp = getluaproto(ci);
    if (fp && (name = luaF_getlocalname(fp, n, currentpc(L, ci))) != 0)
        return name;
    else {
        StkId limit = (ci == L->ci) ? L->top : (ci + 1)->func;
        if (limit - ci->base >= n && n > 0)
            return ldebugStrings + 0;
        else
            return 0;
    }
}

const char* lua_getlocal(lua_State* L, const lua_Debug* ar, int n) {
    CallInfo* ci = L->base_ci + ar->i_ci;
    const char* name = findlocal(L, ci, n);
    if (name)
        luaA_pushobject(L, ci->base + (n - 1));
    return name;
}
#endif
}
