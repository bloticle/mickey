typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef double lua_Number;
typedef struct lua_State lua_State;

#define LUA_TSTRING 4
#define LUA_ERRRUN 2
#define LUA_ERRSYNTAX 3
#define LUA_ERRMEM 4
#define LUA_ERRERR 5

typedef union {
    void *gc;
    void *p;
    lua_Number n;
    int b;
} Value;

typedef struct TValue {
    Value value;
    int tt;
} TValue;

typedef struct TString TString;

struct lua_State {
    void *next;
    lu_byte tt;
    lu_byte marked;
    lu_byte status;
    TValue *top;
    TValue *base;
};

#define setobj(L, obj1, obj2) { const TValue *o2 = (obj2); TValue *o1 = (obj1); o1->value = o2->value; o1->tt = o2->tt; }
#define setobj2s setobj
#define setsvalue2s(L, o, s) { TValue *i_o = (o); i_o->value.gc = (void *)(s); i_o->tt = LUA_TSTRING; }

typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} va_list[1];
#define va_start(ap, fmt) ((void)(fmt), __builtin_va_info(&(ap)))
#define va_end(ap) ((void)0)

extern const char ldebugStrings[];
extern const char *luaO_pushvfstring(lua_State *L, const char *fmt, va_list argp);
extern void addinfo(lua_State *L, const char *msg);
extern void luaG_errormsg(lua_State *L);
extern TString *luaS_newlstr(lua_State *L, const char *str, size_t l);

void luaG_runerror(lua_State *L, const char *fmt, ...) {
    va_list argp;
    va_start(argp, fmt);
    addinfo(L, luaO_pushvfstring(L, fmt, argp));
    va_end(argp);
    luaG_errormsg(L);
}

void seterrorobj(lua_State *L, int errcode, TValue *oldtop) {
    switch (errcode) {
    case LUA_ERRMEM: {
        setsvalue2s(L, oldtop, luaS_newlstr(L, ldebugStrings, 17));
        break;
    }
    case LUA_ERRERR: {
        setsvalue2s(L, oldtop, luaS_newlstr(L, ldebugStrings + 0x12, 23));
        break;
    }
    case LUA_ERRSYNTAX:
    case LUA_ERRRUN: {
        setobj2s(L, oldtop, L->top - 1);
        break;
    }
    }
    L->top = oldtop + 1;
}
