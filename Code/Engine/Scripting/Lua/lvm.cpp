typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef unsigned int Instruction;
#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked
#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_MASKLINE 4
#define LUA_MASKCOUNT 8
#define LUA_HOOKLINE 2
#define LUA_HOOKCOUNT 3
#define LUAI_MAXNUMBER2STR 32

union GCObject;
struct TString {
    CommonHeader;
    lu_byte reserved;
    unsigned int hash;
    size_t len;
};
struct TValue {
    union { GCObject* gc; void* p; double n; int b; } value;
    int tt;
};
typedef TValue* StkId;
struct Proto {
    char pad[0x0C];
    Instruction* code;
    int sizecode;
    int* lineinfo;
};
struct LClosure {
    CommonHeader;
    lu_byte isC;
    lu_byte nupvalues;
    char pad[0x10 - 0x08];
    Proto* p;
};
struct CallInfo {
    StkId base;
    StkId func;
    StkId top;
    const Instruction* savedpc;
};
struct lua_State {
    CommonHeader;
    lu_byte status;
    StkId top;
    StkId base;
    void* l_G;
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
};

#define ttype(o) ((o)->tt)
#define nvalue(o) ((o)->value.n)
#define tsvalue(o) ((TString*)(o)->value.gc)
#define getstr(ts) ((const char*)((ts) + 1))
#define svalue(o) getstr(tsvalue(o))
#define setnvalue(obj, x) { TValue* i_o = (obj); i_o->value.n = (x); i_o->tt = LUA_TNUMBER; }
#define setsvalue2s(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TSTRING; }
#define ci_func(ci) ((LClosure*)((ci)->func->value.gc))
#define pcRel(pc, p) ((int)((pc) - (p)->code) - 1)
#define getline(f, pc) (((f)->lineinfo) ? (f)->lineinfo[pc] : 0)

extern "C" {
extern const char lvmNumFmt[];
int luaO_str2d(const char*, double*);
int sprintf(char*, const char*, ...);
size_t strlen(const char*);
GCObject* luaS_newlstr(lua_State*, const char*, size_t);
void luaD_callhook(lua_State*, int, int);

#ifdef RANGE_LvmStart
#pragma dont_inline on
const TValue* luaV_tonumber(const TValue* obj, TValue* n) {
    double num;
    if (ttype(obj) == LUA_TNUMBER) return obj;
    if (ttype(obj) == LUA_TSTRING && luaO_str2d(svalue(obj), &num)) {
        setnvalue(n, num);
        return n;
    } else
        return 0;
}

int luaV_tostring(lua_State* L, StkId obj) {
    if (ttype(obj) != LUA_TNUMBER)
        return 0;
    else {
        char s[LUAI_MAXNUMBER2STR];
        double n = nvalue(obj);
        sprintf(s, lvmNumFmt, n);
        setsvalue2s(L, obj, luaS_newlstr(L, s, strlen(s)));
        return 1;
    }
}

void traceexec(lua_State* L, const Instruction* pc) {
    lu_byte mask = L->hookmask;
    const Instruction* oldpc = L->savedpc;
    L->savedpc = pc;
    if ((mask & LUA_MASKCOUNT) && L->hookcount == 0) {
        L->hookcount = L->basehookcount;
        luaD_callhook(L, LUA_HOOKCOUNT, -1);
    }
    if (mask & LUA_MASKLINE) {
        Proto* p = ci_func(L->ci)->p;
        int npc = pcRel(pc, p);
        int newline = getline(p, npc);
        if (npc == 0 || pc <= oldpc || newline != getline(p, pcRel(oldpc, p)))
            luaD_callhook(L, LUA_HOOKLINE, newline);
    }
}
#endif
}
