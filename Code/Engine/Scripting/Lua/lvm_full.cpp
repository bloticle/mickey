typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef unsigned char lu_byte;
typedef unsigned int Instruction;
typedef double lua_Number;

#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked

#define LUA_TNIL 0
#define LUA_TBOOLEAN 1
#define LUA_TLIGHTUSERDATA 2
#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_TTABLE 5
#define LUA_TFUNCTION 6
#define LUA_TUSERDATA 7
#define LUA_TTHREAD 8

#define LUA_YIELD 1
#define LUA_MASKLINE 4
#define LUA_MASKCOUNT 8
#define LUA_MULTRET (-1)
#define LUA_COMPAT_VARARG
#define VARARG_ISVARARG 2
#define LFIELDS_PER_FLUSH 50

#define PCRLUA 0
#define PCRC 1
#define PCRYIELD 2

#define WHITE0BIT 0
#define WHITE1BIT 1
#define BLACKBIT 2
#define bitmask(b) (1 << (b))
#define test2bits(x, b1, b2) (((x) & (bitmask(b1) | bitmask(b2))) != 0)
#define testbit(x, b) ((x) & bitmask(b))
#define iswhite(x) test2bits((x)->gch.marked, WHITE0BIT, WHITE1BIT)
#define isblack(x) testbit((x)->gch.marked, BLACKBIT)
#define iscollectable(o) (ttype(o) >= LUA_TSTRING)

#define SIZE_C 9
#define SIZE_B 9
#define SIZE_Bx (SIZE_C + SIZE_B)
#define SIZE_A 8
#define SIZE_OP 6

#define POS_OP 0
#define POS_A (POS_OP + SIZE_OP)
#define POS_C (POS_A + SIZE_A)
#define POS_B (POS_C + SIZE_C)
#define POS_Bx POS_C

#define BITRK (1 << (SIZE_B - 1))
#define ISK(x) ((x) & BITRK)
#define INDEXK(r) ((int)(r) & ~BITRK)
#define MAXARG_Bx ((1 << SIZE_Bx) - 1)
#define MAXARG_sBx (MAXARG_Bx >> 1)

#define MASK1(n, p) ((~((~(Instruction)0) << n)) << p)
#define GET_OPCODE(i) ((OpCode)(((i) >> POS_OP) & MASK1(SIZE_OP, 0)))
#define GETARG_A(i) ((int)(((i) >> POS_A) & MASK1(SIZE_A, 0)))
#define GETARG_B(i) ((int)(((i) >> POS_B) & MASK1(SIZE_B, 0)))
#define GETARG_C(i) ((int)(((i) >> POS_C) & MASK1(SIZE_C, 0)))
#define GETARG_Bx(i) ((int)(((i) >> POS_Bx) & MASK1(SIZE_Bx, 0)))
#define GETARG_sBx(i) (GETARG_Bx(i) - MAXARG_sBx)

typedef enum {
    OP_MOVE,
    OP_LOADK,
    OP_LOADBOOL,
    OP_LOADNIL,
    OP_GETUPVAL,
    OP_GETGLOBAL,
    OP_GETTABLE,
    OP_SETGLOBAL,
    OP_SETUPVAL,
    OP_SETTABLE,
    OP_NEWTABLE,
    OP_SELF,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_MOD,
    OP_POW,
    OP_UNM,
    OP_NOT,
    OP_LEN,
    OP_CONCAT,
    OP_JMP,
    OP_EQ,
    OP_LT,
    OP_LE,
    OP_TEST,
    OP_TESTSET,
    OP_CALL,
    OP_TAILCALL,
    OP_RETURN,
    OP_FORLOOP,
    OP_FORPREP,
    OP_TFORLOOP,
    OP_SETLIST,
    OP_CLOSE,
    OP_CLOSURE,
    OP_VARARG,
    OP_BAND,
    OP_BOR,
    OP_BXOR,
    OP_SHL,
    OP_SHR
} OpCode;

typedef enum {
    TM_INDEX,
    TM_NEWINDEX,
    TM_GC,
    TM_MODE,
    TM_EQ,
    TM_ADD,
    TM_SUB,
    TM_MUL,
    TM_DIV,
    TM_MOD,
    TM_POW,
    TM_UNM,
    TM_LEN,
    TM_LT,
    TM_LE,
    TM_CONCAT,
    TM_CALL,
    TM_N
} TMS;

union GCObject;
struct GCheader {
    CommonHeader;
};
struct TString {
    CommonHeader;
    lu_byte reserved;
    unsigned int hash;
    size_t len;
};
struct Table {
    CommonHeader;
    lu_byte flags;
    lu_byte lsizenode;
    struct Table* metatable;
    void* array;
    void* node;
    void* lastfree;
    GCObject* gclist;
    int sizearray;
};
struct TValue {
    union { GCObject* gc; void* p; lua_Number n; int b; } value;
    int tt;
};
typedef TValue* StkId;
struct UpVal {
    CommonHeader;
    TValue* v;
};
struct Proto {
    CommonHeader;
    char pad0[2];
    TValue* k;
    Instruction* code;
    Proto** p;
    int* lineinfo;
    void* locvars;
    TString** upvalues;
    TString* source;
    int sizeupvalues;
    int sizek;
    int sizecode;
    int sizelineinfo;
    int sizep;
    int sizelocvars;
    int linedefined;
    int lastlinedefined;
    GCObject* gclist;
    lu_byte nups;
    lu_byte numparams;
    lu_byte is_vararg;
    lu_byte maxstacksize;
};
struct CClosure {
    CommonHeader;
    lu_byte isC;
    lu_byte nupvalues;
    GCObject* gclist;
    Table* env;
    void* f;
    TValue upvalue[1];
};
struct LClosure {
    CommonHeader;
    lu_byte isC;
    lu_byte nupvalues;
    GCObject* gclist;
    Table* env;
    Proto* p;
    UpVal* upvals[1];
};
union Closure {
    LClosure l;
    CClosure c;
};
struct CallInfo {
    StkId base;
    StkId func;
    StkId top;
    const Instruction* savedpc;
    int nresults;
    int tailcalls;
};

struct Udata { CommonHeader; char pad[2]; Table* metatable; Table* env; size_t len; };
struct Mbuffer { char* buffer; size_t n; size_t buffsize; };
struct global_State {
    char pad0[0x34];
    Mbuffer buff;
    size_t GCthreshold;
    size_t totalbytes;
    char pad1[0xBC - 0x48];
    TString* tmname[TM_N];
};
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
    char pad_ou[0x68 - 0x44];
    GCObject* openupval;
};
union GCObject {
    GCheader gch;
    TString ts;
    Udata u;
    Table h;
    Closure cl;
    UpVal uv;
};

#define ttype(o) ((o)->tt)
#define ttisnil(o) (ttype(o) == LUA_TNIL)
#define ttisnumber(o) (ttype(o) == LUA_TNUMBER)
#define ttisstring(o) (ttype(o) == LUA_TSTRING)
#define ttistable(o) (ttype(o) == LUA_TTABLE)
#define ttisboolean(o) (ttype(o) == LUA_TBOOLEAN)
#define nvalue(o) ((o)->value.n)
#define bvalue(o) ((o)->value.b)
#define gcvalue(o) ((o)->value.gc)
#define hvalue(o) ((Table*)(o)->value.gc)
#define tsvalue(o) ((TString*)(o)->value.gc)
#define clvalue(o) ((Closure*)(o)->value.gc)
#define l_isfalse(o) (ttisnil(o) || (ttisboolean(o) && bvalue(o) == 0))

#define setnilvalue(obj) ((obj)->tt = LUA_TNIL)
#define setnvalue(obj, x) { TValue* i_o = (obj); i_o->value.n = (x); i_o->tt = LUA_TNUMBER; }
#define setbvalue(obj, x) { TValue* i_o = (obj); i_o->value.b = (x); i_o->tt = LUA_TBOOLEAN; }
#define sethvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TTABLE; }
#define setclvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TFUNCTION; }
#define setobj(L, obj1, obj2) { const TValue* o2 = (obj2); TValue* o1 = (obj1); o1->value = o2->value; o1->tt = o2->tt; }
#define setobj2s setobj
#define setobjs2s setobj
#define setobj2t setobj

#define G(L) ((L)->l_G)
#define luaC_checkGC(L) { if (G(L)->totalbytes >= G(L)->GCthreshold) luaC_step(L); }
#define luaC_objbarrier(L, p, o) { if (iswhite((GCObject*)(o)) && isblack((GCObject*)(p))) luaC_barrierf(L, (GCObject*)(p), (GCObject*)(o)); }
#define luaC_objbarriert(L, t, o) { if (iswhite((GCObject*)(o)) && isblack((GCObject*)(t))) luaC_barrierback(L, t); }
#define luaC_barrier(L, p, v) { if (iscollectable(v) && iswhite(gcvalue(v)) && isblack((GCObject*)(p))) luaC_barrierf(L, (GCObject*)(p), gcvalue(v)); }
#define luaC_barriert(L, t, v) { if (iscollectable(v) && iswhite(gcvalue(v)) && isblack((GCObject*)(t))) luaC_barrierback(L, t); }

#define runtime_check(L, c) { if (!(c)) break; }
#define RA(i) (base + GETARG_A(i))
#define RB(i) (base + GETARG_B(i))
#define RC(i) (base + GETARG_C(i))
#define RKB(i) (ISK(GETARG_B(i)) ? k + INDEXK(GETARG_B(i)) : base + GETARG_B(i))
#define RKC(i) (ISK(GETARG_C(i)) ? k + INDEXK(GETARG_C(i)) : base + GETARG_C(i))
#define KBx(i) (k + GETARG_Bx(i))
#define dojump(L, pc, i) { (pc) += (i); }
#define equalobj(L, o1, o2) (ttype(o1) == ttype(o2) && luaV_equalval(L, o1, o2))
#define Protect(x) { L->savedpc = pc; { x; }; base = L->base; }
#define tonumber(o, n) (ttype(o) == LUA_TNUMBER || (((o) = luaV_tonumber(o, n)) != 0))

#define luai_numadd(a,b) ((a)+(b))
#define luai_numsub(a,b) ((a)-(b))
#define luai_nummul(a,b) ((a)*(b))
#define luai_numdiv(a,b) ((a)/(b))
#define luai_nummod(a,b) ((a) - floor((a)/(b))*(b))
#define luai_numpow(a,b) (pow(a,b))
#define luai_numunm(a) (-(a))

#define arith_op(op, tm) { \
    TValue* rb = RKB(i); \
    TValue* rc = RKC(i); \
    if (ttisnumber(rb) && ttisnumber(rc)) { \
        lua_Number nb = nvalue(rb), nc = nvalue(rc); \
        setnvalue(ra, op(nb, nc)); \
    } else { \
        Protect(Arith(L, ra, rb, rc, tm)); \
    } \
}

#define bit_op(op) { \
    TValue* rb = RKB(i); \
    TValue* rc = RKC(i); \
    if (ttisnumber(rb) && ttisnumber(rc)) { \
        unsigned int b = (unsigned int)nvalue(rb); \
        unsigned int c = (unsigned int)nvalue(rc); \
        setnvalue(ra, (lua_Number)(b op c)); \
    } else { \
        luaG_aritherror(L, rb, rc); \
    } \
}

extern "C" {

#define LUA_MASKLINE 4
#define LUA_MASKCOUNT 8
#define LUA_HOOKLINE 2
#define LUA_HOOKCOUNT 3
#define LUAI_MAXNUMBER2STR 32
#define MAXTAGLOOP 100
#define MAX_SIZET ((size_t)(~(size_t)0) - 2)
#define pvalue(o) ((o)->value.p)
#define uvalue(o) ((Udata*)(o)->value.gc)
#define getstr(ts) ((const char*)((ts) + 1))
#define svalue(o) getstr(tsvalue(o))
#define setsvalue2s(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TSTRING; }
#define savestack(L, p) ((char*)(p) - (char*)(L)->stack)
#define restorestack(L, n) ((TValue*)((char*)(L)->stack + (n)))
#define luaD_checkstack(L, n) if ((char*)L->stack_last - (char*)L->top <= (n)*(int)sizeof(TValue)) luaD_growstack(L, n);
#define gfasttm(g, et, e) ((et) == 0 ? 0 : ((et)->flags & (1u << (e))) ? 0 : luaT_gettm(et, e, (g)->tmname[e]))
#define fasttm(l, et, e) gfasttm(G(l), et, e)
#define luai_numeq(a,b) ((a)==(b))
#define luai_numlt(a,b) ((a)<(b))
#define luai_numle(a,b) ((a)<=(b))
#define ci_func(ci) ((LClosure*)((ci)->func->value.gc))
#define pcRel(pc, p) ((int)((pc) - (p)->code) - 1)
#define getline(f, pc) (((f)->lineinfo) ? (f)->lineinfo[pc] : 0)
#define ttisfunction(o) (ttype(o) == LUA_TFUNCTION)

extern const TValue luaO_nilobject_;
void* memcpy(void*, const void*, size_t);
int strcoll(const char*, const char*);
size_t strlen(const char*);
int sprintf(char*, const char*, ...);
int luaO_str2d(const char*, lua_Number*);
int luaO_rawequalObj(const TValue*, const TValue*);
TString* luaS_newlstr(lua_State*, const char*, size_t);
void luaD_callhook(lua_State*, int, int);
const TValue* luaH_get(Table*, const TValue*);
TValue* luaH_set(lua_State*, Table*, const TValue*);
const TValue* luaT_gettm(Table*, TMS, TString*);
const TValue* luaT_gettmbyobj(lua_State*, const TValue*, TMS);
int luaG_ordererror(lua_State*, const TValue*, const TValue*);
void luaG_concaterror(lua_State*, StkId, StkId);
char* luaZ_openspace(lua_State*, Mbuffer*, size_t);

#define luaO_nilobject (&luaO_nilobject_)

double floor(double);
double pow(double, double);












int luaD_precall(lua_State*, StkId, int);
int luaD_poscall(lua_State*, StkId);
void luaD_call(lua_State*, StkId, int);
void luaD_growstack(lua_State*, int);
Closure* luaF_newLclosure(lua_State*, int, Table*);
UpVal* luaF_findupval(lua_State*, StkId);
void luaF_close(lua_State*, StkId);
void luaC_step(lua_State*);
void luaC_barrierf(lua_State*, GCObject*, GCObject*);
void luaC_barrierback(lua_State*, Table*);
int luaO_fb2int(int);
Table* luaH_new(lua_State*, int, int);
void luaH_resizearray(lua_State*, Table*, int);
TValue* luaH_setnum(lua_State*, Table*, int);
int luaH_getn(Table*);
void luaG_typeerror(lua_State*, const TValue*, const char*);
void luaG_aritherror(lua_State*, const TValue*, const TValue*);
void luaG_runerror(lua_State*, const char*, ...);

#pragma fp_contract on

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
        sprintf(s, "%.14g", n);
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

static void callTMres(lua_State* L, StkId res, const TValue* f, const TValue* p1, const TValue* p2) {
    ptrdiff_t result = savestack(L, res);
    setobj2s(L, L->top, f);
    setobj2s(L, L->top + 1, p1);
    setobj2s(L, L->top + 2, p2);
    luaD_checkstack(L, 3);
    L->top += 3;
    luaD_call(L, L->top - 3, 1);
    res = restorestack(L, result);
    L->top--;
    setobj2s(L, res, L->top);
}

static void callTM(lua_State* L, const TValue* f, const TValue* p1, const TValue* p2, const TValue* p3) {
    setobj2s(L, L->top, f);
    setobj2s(L, L->top + 1, p1);
    setobj2s(L, L->top + 2, p2);
    setobj2s(L, L->top + 3, p3);
    luaD_checkstack(L, 4);
    L->top += 4;
    luaD_call(L, L->top - 4, 0);
}

void luaV_gettable(lua_State* L, const TValue* t, TValue* key, StkId val) {
    int loop;
    for (loop = 0; loop < MAXTAGLOOP; loop++) {
        const TValue* tm;
        if (ttistable(t)) {
            Table* h = hvalue(t);
            const TValue* res = luaH_get(h, key);
            if (!ttisnil(res) || (tm = fasttm(L, h->metatable, TM_INDEX)) == 0) {
                setobj2s(L, val, res);
                return;
            }
        } else if (ttisnil(tm = luaT_gettmbyobj(L, t, TM_INDEX)))
            luaG_typeerror(L, t, "index");
        if (ttisfunction(tm)) {
            callTMres(L, val, tm, t, key);
            return;
        }
        t = tm;
    }
    luaG_runerror(L, "loop in gettable");
}

void luaV_settable(lua_State* L, const TValue* t, TValue* key, StkId val) {
    int loop;
    TValue temp;
    for (loop = 0; loop < MAXTAGLOOP; loop++) {
        const TValue* tm;
        if (ttistable(t)) {
            Table* h = hvalue(t);
            TValue* oldval = luaH_set(L, h, key);
            if (!ttisnil(oldval) || (tm = fasttm(L, h->metatable, TM_NEWINDEX)) == 0) {
                setobj2t(L, oldval, val);
                luaC_barriert(L, h, val);
                return;
            }
        } else if (ttisnil(tm = luaT_gettmbyobj(L, t, TM_NEWINDEX)))
            luaG_typeerror(L, t, "index");
        if (ttisfunction(tm)) {
            callTM(L, tm, t, key, val);
            return;
        }
        setobj(L, &temp, tm);
        t = &temp;
    }
    luaG_runerror(L, "loop in settable");
}

static int call_binTM(lua_State* L, const TValue* p1, const TValue* p2, StkId res, TMS event) {
    const TValue* tm = luaT_gettmbyobj(L, p1, event);
    if (ttisnil(tm))
        tm = luaT_gettmbyobj(L, p2, event);
    if (ttisnil(tm)) return 0;
    callTMres(L, res, tm, p1, p2);
    return 1;
}

static const TValue* get_compTM(lua_State* L, Table* mt1, Table* mt2, TMS event) {
    const TValue* tm1 = fasttm(L, mt1, event);
    const TValue* tm2;
    if (tm1 == 0) return 0;
    if (mt1 == mt2) return tm1;
    tm2 = fasttm(L, mt2, event);
    if (tm2 == 0) return 0;
    if (luaO_rawequalObj(tm1, tm2))
        return tm1;
    return 0;
}

static int call_orderTM(lua_State* L, const TValue* p1, const TValue* p2, TMS event) {
    const TValue* tm1 = luaT_gettmbyobj(L, p1, event);
    const TValue* tm2;
    if (ttisnil(tm1)) return -1;
    tm2 = luaT_gettmbyobj(L, p2, event);
    if (!luaO_rawequalObj(tm1, tm2))
        return -1;
    callTMres(L, L->top, tm1, p1, p2);
    return !l_isfalse(L->top);
}

static int l_strcmp(const TString* ls, const TString* rs) {
    const char* l = getstr(ls);
    size_t ll = ls->len;
    const char* r = getstr(rs);
    size_t lr = rs->len;
    for (;;) {
        int temp = strcoll(l, r);
        if (temp != 0) return temp;
        else {
            size_t len = strlen(l);
            if (len == lr)
                return (len == ll) ? 0 : 1;
            else if (len == ll)
                return -1;
            len++;
            l += len; ll -= len; r += len; lr -= len;
        }
    }
}

int luaV_lessthan(lua_State* L, const TValue* l, const TValue* r) {
    int res;
    if (ttype(l) != ttype(r))
        return luaG_ordererror(L, l, r);
    else if (ttisnumber(l))
        return luai_numlt(nvalue(l), nvalue(r));
    else if (ttisstring(l))
        return l_strcmp(tsvalue(l), tsvalue(r)) < 0;
    else if ((res = call_orderTM(L, l, r, TM_LT)) != -1)
        return res;
    return luaG_ordererror(L, l, r);
}

static int lessequal(lua_State* L, const TValue* l, const TValue* r) {
    int res;
    if (ttype(l) != ttype(r))
        return luaG_ordererror(L, l, r);
    else if (ttisnumber(l))
        return luai_numle(nvalue(l), nvalue(r));
    else if (ttisstring(l))
        return l_strcmp(tsvalue(l), tsvalue(r)) <= 0;
    else if ((res = call_orderTM(L, l, r, TM_LE)) != -1)
        return res;
    else if ((res = call_orderTM(L, r, l, TM_LT)) != -1)
        return !res;
    return luaG_ordererror(L, l, r);
}

int luaV_equalval(lua_State* L, const TValue* t1, const TValue* t2) {
    const TValue* tm;
    switch (ttype(t1)) {
        case LUA_TNIL: return 1;
        case LUA_TNUMBER: return luai_numeq(nvalue(t1), nvalue(t2));
        case LUA_TBOOLEAN: return bvalue(t1) == bvalue(t2);
        case LUA_TLIGHTUSERDATA: return pvalue(t1) == pvalue(t2);
        case LUA_TUSERDATA: {
            if (uvalue(t1) == uvalue(t2)) return 1;
            tm = get_compTM(L, uvalue(t1)->metatable, uvalue(t2)->metatable, TM_EQ);
            break;
        }
        case LUA_TTABLE: {
            if (hvalue(t1) == hvalue(t2)) return 1;
            tm = get_compTM(L, hvalue(t1)->metatable, hvalue(t2)->metatable, TM_EQ);
            break;
        }
        default: return gcvalue(t1) == gcvalue(t2);
    }
    if (tm == 0) return 0;
    callTMres(L, L->top, tm, t1, t2);
    return !l_isfalse(L->top);
}

void luaV_concat(lua_State* L, int total, int last) {
    do {
        StkId top = L->base + last + 1;
        int n = 2;
        if (!(ttisstring(top - 2) || ttisnumber(top - 2)) || !((ttisstring(top - 1)) || luaV_tostring(L, top - 1))) {
            if (!call_binTM(L, top - 2, top - 1, top - 2, TM_CONCAT))
                luaG_concaterror(L, top - 2, top - 1);
        } else if (tsvalue(top - 1)->len == 0) {
            (void)(ttisstring(top - 2) || luaV_tostring(L, top - 2));
        } else {
            size_t tl = tsvalue(top - 1)->len;
            char* buffer;
            int i;
            for (n = 1; n < total && (ttisstring(top - n - 1) || luaV_tostring(L, top - n - 1)); n++) {
                size_t l = tsvalue(top - n - 1)->len;
                if (l >= MAX_SIZET - tl) luaG_runerror(L, "string length overflow");
                tl += l;
            }
            buffer = luaZ_openspace(L, &G(L)->buff, tl);
            tl = 0;
            for (i = n; i > 0; i--) {
                size_t l = tsvalue(top - i)->len;
                memcpy(buffer + tl, svalue(top - i), l);
                tl += l;
            }
            setsvalue2s(L, top - n, luaS_newlstr(L, buffer, tl));
        }
        total -= n - 1;
        last -= n - 1;
    } while (total > 1);
}

#pragma fp_contract on
static void Arith(lua_State* L, StkId ra, const TValue* rb, const TValue* rc, TMS op) {
    TValue tempb, tempc;
    const TValue *b, *c;
    if ((b = luaV_tonumber(rb, &tempb)) != 0 && (c = luaV_tonumber(rc, &tempc)) != 0) {
        lua_Number nb = nvalue(b), nc = nvalue(c);
        switch (op) {
            case TM_ADD: setnvalue(ra, luai_numadd(nb, nc)); break;
            case TM_SUB: setnvalue(ra, luai_numsub(nb, nc)); break;
            case TM_MUL: setnvalue(ra, luai_nummul(nb, nc)); break;
            case TM_DIV: setnvalue(ra, luai_numdiv(nb, nc)); break;
            case TM_MOD: setnvalue(ra, luai_nummod(nb, nc)); break;
            case TM_POW: setnvalue(ra, luai_numpow(nb, nc)); break;
            case TM_UNM: setnvalue(ra, luai_numunm(nb)); break;
            default: break;
        }
    } else if (!call_binTM(L, rb, rc, ra, op))
        luaG_aritherror(L, rb, rc);
}

#pragma fp_contract on
void luaV_execute(lua_State* L, int nexeccalls) {
    LClosure* cl;
    StkId base;
    TValue* k;
    const Instruction* pc;
 reentry:
    pc = L->savedpc;
    cl = &clvalue(L->ci->func)->l;
    base = L->base;
    k = cl->p->k;
    for (;;) {
        const Instruction i = *pc++;
        StkId ra;
        if ((L->hookmask & (LUA_MASKLINE | LUA_MASKCOUNT)) &&
            (--L->hookcount == 0 || L->hookmask & LUA_MASKLINE)) {
            traceexec(L, pc);
            if (L->status == LUA_YIELD) {
                L->savedpc = pc - 1;
                return;
            }
            base = L->base;
        }
        ra = RA(i);
        switch (GET_OPCODE(i)) {
            case OP_MOVE: {
                setobjs2s(L, ra, RB(i));
                continue;
            }
            case OP_LOADK: {
                setobj2s(L, ra, KBx(i));
                continue;
            }
            case OP_LOADBOOL: {
                setbvalue(ra, GETARG_B(i));
                if (GETARG_C(i)) pc++;
                continue;
            }
            case OP_LOADNIL: {
                TValue* rb = RB(i);
                do {
                    setnilvalue(rb--);
                } while (rb >= ra);
                continue;
            }
            case OP_GETUPVAL: {
                int b = GETARG_B(i);
                setobj2s(L, ra, cl->upvals[b]->v);
                continue;
            }
            case OP_GETGLOBAL: {
                TValue g;
                TValue* rb = KBx(i);
                sethvalue(L, &g, cl->env);
                Protect(luaV_gettable(L, &g, rb, ra));
                continue;
            }
            case OP_GETTABLE: {
                Protect(luaV_gettable(L, RB(i), RKC(i), ra));
                continue;
            }
            case OP_SETGLOBAL: {
                TValue g;
                sethvalue(L, &g, cl->env);
                Protect(luaV_settable(L, &g, KBx(i), ra));
                continue;
            }
            case OP_SETUPVAL: {
                UpVal* uv = cl->upvals[GETARG_B(i)];
                setobj(L, uv->v, ra);
                luaC_barrier(L, uv, ra);
                continue;
            }
            case OP_SETTABLE: {
                Protect(luaV_settable(L, ra, RKB(i), RKC(i)));
                continue;
            }
            case OP_NEWTABLE: {
                int b = GETARG_B(i);
                int c = GETARG_C(i);
                sethvalue(L, ra, luaH_new(L, luaO_fb2int(b), luaO_fb2int(c)));
                Protect(luaC_checkGC(L));
                continue;
            }
            case OP_SELF: {
                StkId rb = RB(i);
                setobjs2s(L, ra + 1, rb);
                Protect(luaV_gettable(L, rb, RKC(i), ra));
                continue;
            }
            case OP_ADD: {
                arith_op(luai_numadd, TM_ADD);
                continue;
            }
            case OP_SUB: {
                arith_op(luai_numsub, TM_SUB);
                continue;
            }
            case OP_MUL: {
                arith_op(luai_nummul, TM_MUL);
                continue;
            }
            case OP_DIV: {
                arith_op(luai_numdiv, TM_DIV);
                continue;
            }
            case OP_MOD: {
                arith_op(luai_nummod, TM_MOD);
                continue;
            }
            case OP_POW: {
                arith_op(luai_numpow, TM_POW);
                continue;
            }
            case OP_UNM: {
                TValue* rb = RB(i);
                if (ttisnumber(rb)) {
                    lua_Number nb = nvalue(rb);
                    setnvalue(ra, luai_numunm(nb));
                } else {
                    Protect(Arith(L, ra, rb, rb, TM_UNM));
                }
                continue;
            }
            case OP_NOT: {
                int res = l_isfalse(RB(i));
                setbvalue(ra, res);
                continue;
            }
            case OP_BAND: {
                bit_op(&);
                continue;
            }
            case OP_BOR: {
                bit_op(|);
                continue;
            }
            case OP_BXOR: {
                bit_op(^);
                continue;
            }
            case OP_SHL: {
                bit_op(<<);
                continue;
            }
            case OP_SHR: {
                bit_op(>>);
                continue;
            }
            case OP_LEN: {
                const TValue* rb = RB(i);
                switch (ttype(rb)) {
                    case LUA_TTABLE: {
                        setnvalue(ra, (lua_Number)luaH_getn(hvalue(rb)));
                        break;
                    }
                    case LUA_TSTRING: {
                        setnvalue(ra, (lua_Number)tsvalue(rb)->len);
                        break;
                    }
                    default: {
                        Protect(
                            if (!call_binTM(L, rb, luaO_nilobject, ra, TM_LEN))
                                luaG_typeerror(L, rb, "get length of");
                        )
                    }
                }
                continue;
            }
            case OP_CONCAT: {
                int b = GETARG_B(i);
                int c = GETARG_C(i);
                Protect(luaV_concat(L, c - b + 1, c); luaC_checkGC(L));
                setobjs2s(L, RA(i), base + b);
                continue;
            }
            case OP_JMP: {
                dojump(L, pc, GETARG_sBx(i));
                continue;
            }
            case OP_EQ: {
                TValue* rb = RKB(i);
                TValue* rc = RKC(i);
                Protect(
                    if (equalobj(L, rb, rc) == GETARG_A(i))
                        dojump(L, pc, GETARG_sBx(*pc));
                )
                pc++;
                continue;
            }
            case OP_LT: {
                Protect(
                    if (luaV_lessthan(L, RKB(i), RKC(i)) == GETARG_A(i))
                        dojump(L, pc, GETARG_sBx(*pc));
                )
                pc++;
                continue;
            }
            case OP_LE: {
                Protect(
                    if (lessequal(L, RKB(i), RKC(i)) == GETARG_A(i))
                        dojump(L, pc, GETARG_sBx(*pc));
                )
                pc++;
                continue;
            }
            case OP_TEST: {
                if (l_isfalse(ra) != GETARG_C(i))
                    dojump(L, pc, GETARG_sBx(*pc));
                pc++;
                continue;
            }
            case OP_TESTSET: {
                TValue* rb = RB(i);
                if (l_isfalse(rb) != GETARG_C(i)) {
                    setobjs2s(L, ra, rb);
                    dojump(L, pc, GETARG_sBx(*pc));
                }
                pc++;
                continue;
            }
            case OP_CALL: {
                int b = GETARG_B(i);
                int nresults = GETARG_C(i) - 1;
                if (b != 0) L->top = ra + b;
                L->savedpc = pc;
                switch (luaD_precall(L, ra, nresults)) {
                    case PCRLUA: {
                        nexeccalls++;
                        goto reentry;
                    }
                    case PCRC: {
                        if (nresults >= 0) L->top = L->ci->top;
                        base = L->base;
                        continue;
                    }
                    default: {
                        return;
                    }
                }
            }
            case OP_TAILCALL: {
                int b = GETARG_B(i);
                if (b != 0) L->top = ra + b;
                L->savedpc = pc;
                switch (luaD_precall(L, ra, LUA_MULTRET)) {
                    case PCRLUA: {
                        CallInfo* ci = L->ci - 1;
                        int aux;
                        StkId func = ci->func;
                        StkId pfunc = (ci + 1)->func;
                        if (L->openupval) luaF_close(L, ci->base);
                        L->base = ci->base = ci->func + ((ci + 1)->base - pfunc);
                        for (aux = 0; pfunc + aux < L->top; aux++)
                            setobjs2s(L, func + aux, pfunc + aux);
                        ci->top = L->top = func + aux;
                        ci->savedpc = L->savedpc;
                        ci->tailcalls++;
                        L->ci--;
                        goto reentry;
                    }
                    case PCRC: {
                        base = L->base;
                        continue;
                    }
                    default: {
                        return;
                    }
                }
            }
            case OP_RETURN: {
                int b = GETARG_B(i);
                if (b != 0) L->top = ra + b - 1;
                if (L->openupval) luaF_close(L, base);
                L->savedpc = pc;
                b = luaD_poscall(L, ra);
                if (--nexeccalls == 0)
                    return;
                else {
                    if (b) L->top = L->ci->top;
                    goto reentry;
                }
            }
            case OP_FORLOOP: {
                lua_Number step = nvalue(ra + 2);
                lua_Number idx = luai_numadd(nvalue(ra), step);
                lua_Number limit = nvalue(ra + 1);
                if (0 < step ? idx <= limit : limit <= idx) {
                    dojump(L, pc, GETARG_sBx(i));
                    setnvalue(ra, idx);
                    setnvalue(ra + 3, idx);
                }
                continue;
            }
            case OP_FORPREP: {
                const TValue* init = ra;
                const TValue* plimit = ra + 1;
                const TValue* pstep = ra + 2;
                L->savedpc = pc;
                if (!tonumber(init, ra))
                    luaG_runerror(L, "'for' initial value must be a number");
                else if (!tonumber(plimit, ra + 1))
                    luaG_runerror(L, "'for' limit must be a number");
                else if (!tonumber(pstep, ra + 2))
                    luaG_runerror(L, "'for' step must be a number");
                setnvalue(ra, luai_numsub(nvalue(ra), nvalue(pstep)));
                dojump(L, pc, GETARG_sBx(i));
                continue;
            }
            case OP_TFORLOOP: {
                StkId cb = ra + 3;
                setobjs2s(L, cb + 2, ra + 2);
                setobjs2s(L, cb + 1, ra + 1);
                setobjs2s(L, cb, ra);
                L->top = cb + 3;
                Protect(luaD_call(L, cb, GETARG_C(i)));
                L->top = L->ci->top;
                cb = RA(i) + 3;
                if (!ttisnil(cb)) {
                    setobjs2s(L, cb - 1, cb);
                    dojump(L, pc, GETARG_sBx(*pc));
                }
                pc++;
                continue;
            }
            case OP_SETLIST: {
                int n = GETARG_B(i);
                int c = GETARG_C(i);
                int last;
                Table* h;
                if (n == 0) {
                    n = (int)(L->top - ra) - 1;
                    L->top = L->ci->top;
                }
                if (c == 0) c = (int)(*pc++);
                runtime_check(L, ttistable(ra));
                h = hvalue(ra);
                last = ((c - 1) * LFIELDS_PER_FLUSH) + n;
                if (last > h->sizearray)
                    luaH_resizearray(L, h, last);
                for (; n > 0; n--) {
                    TValue* val = ra + n;
                    setobj2t(L, luaH_setnum(L, h, last--), val);
                    luaC_barriert(L, h, val);
                }
                continue;
            }
            case OP_CLOSE: {
                luaF_close(L, ra);
                continue;
            }
            case OP_CLOSURE: {
                Proto* p;
                Closure* ncl;
                int nup, j;
                p = cl->p->p[GETARG_Bx(i)];
                nup = p->nups;
                ncl = luaF_newLclosure(L, nup, cl->env);
                ncl->l.p = p;
                for (j = 0; j < nup; j++, pc++) {
                    if (GET_OPCODE(*pc) == OP_GETUPVAL)
                        ncl->l.upvals[j] = cl->upvals[GETARG_B(*pc)];
                    else {
                        ncl->l.upvals[j] = luaF_findupval(L, base + GETARG_B(*pc));
                    }
                }
                setclvalue(L, ra, ncl);
                Protect(luaC_checkGC(L));
                continue;
            }
            case OP_VARARG: {
                int b = GETARG_B(i) - 1;
                int j;
                CallInfo* ci = L->ci;
                int n = (int)(ci->base - ci->func) - cl->p->numparams - 1;
                if (b == LUA_MULTRET) {
                    Protect(
                        if ((char*)L->stack_last - (char*)L->top <= n * (int)sizeof(TValue))
                            luaD_growstack(L, n);
                    );
                    ra = RA(i);
                    b = n;
                    L->top = ra + n;
                }
                for (j = 0; j < b; j++) {
                    if (j < n) {
                        setobjs2s(L, ra + j, ci->base - n + j);
                    } else {
                        setnilvalue(ra + j);
                    }
                }
                continue;
            }
        }
    }
}
}
