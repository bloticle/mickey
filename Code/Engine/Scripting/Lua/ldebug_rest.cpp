typedef unsigned int size_t;
typedef int ptrdiff_t;
#define NULL 0

typedef unsigned char lu_byte;
typedef unsigned int Instruction;
typedef ptrdiff_t lu_int32;

#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked

#define LUA_TNIL      0
#define LUA_TBOOLEAN  1
#define LUA_TNUMBER   3
#define LUA_TSTRING   4
#define LUA_TTABLE    5
#define LUA_TFUNCTION 6

#define LUA_ERRRUN 2
#define LUA_ERRERR 5

#define LUA_IDSIZE 60
#define MAXSTACK   250

#define VARARG_HASARG   1
#define VARARG_ISVARARG 2
#define VARARG_NEEDSARG 4

#define NO_REG ((1 << 8) - 1)

/* Instruction decoding */
#define SIZE_C  9
#define SIZE_B  9
#define SIZE_Bx (SIZE_C + SIZE_B)
#define SIZE_A  8
#define SIZE_OP 6

#define POS_OP 0
#define POS_A  (POS_OP + SIZE_OP)
#define POS_C  (POS_A + SIZE_A)
#define POS_B  (POS_C + SIZE_C)
#define POS_Bx POS_C

#define MASK1(n,p) ((~((~(Instruction)0)<<(n)))<<(p))
#define GET_OPCODE(i) ((OpCode)(((i)>>POS_OP) & MASK1(SIZE_OP,0)))
#define GETARG_A(i)   ((int)(((i)>>POS_A) & MASK1(SIZE_A,0)))
#define GETARG_B(i)   ((int)(((i)>>POS_B) & MASK1(SIZE_B,0)))
#define GETARG_C(i)   ((int)(((i)>>POS_C) & MASK1(SIZE_C,0)))
#define GETARG_Bx(i)  ((int)(((i)>>POS_Bx) & MASK1(SIZE_Bx,0)))
#define MAXARG_Bx     ((1<<SIZE_Bx)-1)
#define MAXARG_sBx    (MAXARG_Bx>>1)
#define GETARG_sBx(i) (GETARG_Bx(i)-MAXARG_sBx)

#define BITRK      (1 << (SIZE_B - 1))
#define ISK(x)     ((x) & BITRK)
#define INDEXK(r)  ((int)(r) & ~BITRK)

enum OpMode { iABC, iABx, iAsBx };
enum OpArgMask { OpArgN, OpArgU, OpArgR, OpArgK };

#define getOpMode(m)  ((enum OpMode)(luaP_opmodes[m] & 3))
#define getBMode(m)   ((enum OpArgMask)((luaP_opmodes[m] >> 4) & 3))
#define getCMode(m)   ((enum OpArgMask)((luaP_opmodes[m] >> 2) & 3))
#define testAMode(m)  (luaP_opmodes[m] & (1 << 6))
#define testTMode(m)  (luaP_opmodes[m] & (1 << 7))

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
    OP_VARARG
} OpCode;

#define NUM_OPCODES 0x2B

union GCObject;
struct Table;

struct TString {
    char pad[0x10];
};
#define getstr(ts) ((const char*)((ts) + 1))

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

struct Proto {
    CommonHeader;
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

struct CallInfo {
    StkId base;
    StkId func;
    StkId top;
    const Instruction* savedpc;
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
    void (*hook)(lua_State*, void*);
    TValue l_gt;
    TValue env;
    GCObject* openupval;
    GCObject* gclist;
    void* errorJmp;
    ptrdiff_t errfunc;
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
    char short_src[LUA_IDSIZE];
    int i_ci;
};

#define cast(t, exp)    ((t)(exp))
#define cast_int(i)     cast(int, (i))
#define ttype(o)        ((o)->tt)
#define ttisstring(o)   (ttype(o) == LUA_TSTRING)
#define ttisfunction(o) (ttype(o) == LUA_TFUNCTION)
#define tsvalue(o)      ((TString*)((o)->value.gc))
#define clvalue(o)      ((Closure*)((o)->value.gc))
#define svalue(o)       getstr(tsvalue(o))
#define isLua(ci)       (ttisfunction((ci)->func) && !clvalue((ci)->func)->c.isC)
#define ci_func(ci)     (clvalue((ci)->func))
#define f_isLua(ci)     (!ci_func(ci)->c.isC)

#define setnilvalue(obj) ((obj)->tt = LUA_TNIL)
#define setbvalue(obj, x) { TValue* i_o = (obj); i_o->value.b = (x); i_o->tt = LUA_TBOOLEAN; }
#define sethvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = cast(GCObject*, (x)); i_o->tt = LUA_TTABLE; }
#define setclvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = cast(GCObject*, (x)); i_o->tt = LUA_TFUNCTION; }
#define setobj(L, obj1, obj2) { const TValue* o2 = (obj2); TValue* o1 = (obj1); o1->value = o2->value; o1->tt = o2->tt; }
#define setobj2s(L, obj1, obj2) setobj(L, obj1, obj2)

#define restorestack(L, n) ((TValue*)((char*)(L)->stack + (n)))
#define luaD_checkstack(L, n) if ((char*)(L)->stack_last - (char*)(L)->top <= (n)*(int)sizeof(TValue)) luaD_growstack(L, n);
#define incr_top(L) { luaD_checkstack(L, 1); (L)->top++; }

#define check(x)        { if (!(x)) return 0; }
#define checkjump(pt, pc) check(0 <= (pc) && (pc) < (pt)->sizecode)
#define checkreg(pt, reg) check((reg) < (pt)->maxstacksize)

#define luaV_tonumber(o, n) (ttype(o) == LUA_TNUMBER ? (o) : luaV_tonumber_(o, n))
#define tonumber(o, n) (ttype(o) == LUA_TNUMBER || (((o) = luaV_tonumber_(o, n)) != NULL))

extern "C" {
extern const char ldebugStrings[];
extern const lu_byte luaP_opmodes[];
extern const char* const luaT_typenames[];

char* strchr(const char*, int);

int currentpc(lua_State*, CallInfo*);
int currentline(lua_State*, CallInfo*);
Proto* getluaproto(CallInfo*);
void luaG_runerror(lua_State* L, const char* fmt, ...);
void luaD_throw(lua_State* L, int errcode);
void luaD_growstack(lua_State* L, int n);
void luaD_call(lua_State* L, StkId func, int nResults);
const char* luaF_getlocalname(const Proto* f, int local_number, int pc);
const char* luaO_pushfstring(lua_State* L, const char* fmt, ...);
void luaO_chunkid(char* out, const char* source, size_t bufflen);
Table* luaH_new(lua_State* L, int narray, int nhash);
TValue* luaH_setnum(lua_State* L, Table* t, int key);
const TValue* luaV_tonumber_(const TValue* obj, TValue* n);

// noauto handles inlining

static void funcinfo(lua_Debug* ar, Closure* cl) {
    if (cl->c.isC) {
        ar->source = ldebugStrings + 0x0D;
        ar->linedefined = -1;
        ar->lastlinedefined = -1;
        ar->what = ldebugStrings + 0x12;
    } else {
        ar->source = getstr(cl->l.p->source);
        ar->linedefined = cl->l.p->linedefined;
        ar->lastlinedefined = cl->l.p->lastlinedefined;
        ar->what = (ar->linedefined == 0) ? (ldebugStrings + 0x14) : (ldebugStrings + 0x19);
    }
    luaO_chunkid(ar->short_src, ar->source, LUA_IDSIZE);
}

static void info_tailcall(lua_Debug* ar) {
    ar->name = ar->namewhat = ldebugStrings + 0x1D;
    ar->what = ldebugStrings + 0x1E;
    ar->lastlinedefined = ar->linedefined = ar->currentline = -1;
    ar->source = ldebugStrings + 0x23;
    luaO_chunkid(ar->short_src, ar->source, LUA_IDSIZE);
    ar->nups = 0;
}

static void collectvalidlines(lua_State* L, Closure* f) {
    if (f == NULL || f->c.isC) {
        setnilvalue(L->top);
    } else {
        Table* t = luaH_new(L, 0, 0);
        int* lineinfo = f->l.p->lineinfo;
        int i;
        for (i = 0; i < f->l.p->sizelineinfo; i++)
            setbvalue(luaH_setnum(L, t, lineinfo[i]), 1);
        sethvalue(L, L->top, t);
    }
    incr_top(L);
}

static const char* getfuncname(lua_State* L, CallInfo* ci, const char** name);

static int auxgetinfo(lua_State* L, const char* what, lua_Debug* ar, Closure* f, CallInfo* ci) {
    int status = 1;
    if (f == NULL) {
        info_tailcall(ar);
        return status;
    }
    for (; *what; what++) {
        switch (*what) {
            case 'S': {
                funcinfo(ar, f);
                break;
            }
            case 'l': {
                ar->currentline = (ci) ? currentline(L, ci) : -1;
                break;
            }
            case 'u': {
                ar->nups = f->c.nupvalues;
                break;
            }
            case 'n': {
                ar->namewhat = (ci) ? getfuncname(L, ci, &ar->name) : NULL;
                if (ar->namewhat == NULL) {
                    ar->namewhat = ldebugStrings + 0x1D;
                    ar->name = NULL;
                }
                break;
            }
            case 'L':
            case 'f':
                break;
            default:
                status = 0;
        }
    }
    return status;
}

int lua_getinfo(lua_State* L, const char* what, lua_Debug* ar) {
    int status;
    Closure* f = NULL;
    CallInfo* ci = NULL;
    if (*what == '>') {
        StkId func = L->top - 1;
        what++;
        f = clvalue(func);
        L->top--;
    } else if (ar->i_ci != 0) {
        ci = L->base_ci + ar->i_ci;
        f = clvalue(ci->func);
    }
    status = auxgetinfo(L, what, ar, f, ci);
    if (strchr(what, 'f')) {
        if (f == NULL) setnilvalue(L->top);
        else setclvalue(L, L->top, f);
        incr_top(L);
    }
    if (strchr(what, 'L'))
        collectvalidlines(L, f);
    return status;
}

static int precheck(const Proto* pt) {
    check(pt->maxstacksize <= MAXSTACK);
    check(pt->numparams + (pt->is_vararg & VARARG_HASARG) <= pt->maxstacksize);
    check(!(pt->is_vararg & VARARG_NEEDSARG) || (pt->is_vararg & VARARG_HASARG));
    check(pt->sizeupvalues <= pt->nups);
    check(pt->sizelineinfo == pt->sizecode || pt->sizelineinfo == 0);
    check(pt->sizecode > 0 && GET_OPCODE(pt->code[pt->sizecode - 1]) == OP_RETURN);
    return 1;
}

static int checkopenop(Instruction i) {
    switch (GET_OPCODE(i)) {
        case OP_CALL:
        case OP_TAILCALL:
        case OP_RETURN:
        case OP_SETLIST: {
            check(GETARG_B(i) == 0);
            return 1;
        }
        default:
            return 0;
    }
}

static int checkArgMode(const Proto* pt, int r, enum OpArgMask mode) {
    switch (mode) {
        case OpArgN: check(r == 0); break;
        case OpArgU: break;
        case OpArgR: checkreg(pt, r); break;
        case OpArgK:
            check(ISK(r) ? INDEXK(r) < pt->sizek : r < pt->maxstacksize);
            break;
    }
    return 1;
}

Instruction symbexec(const Proto* pt, int lastpc, int reg) {
    int pc;
    int last;
    last = pt->sizecode - 1;
    check(precheck(pt));
    for (pc = 0; pc < lastpc; pc++) {
        Instruction i = pt->code[pc];
        OpCode op = GET_OPCODE(i);
        int a = GETARG_A(i);
        int b = 0;
        int c = 0;
        check(op < NUM_OPCODES);
        checkreg(pt, a);
        switch (getOpMode(op)) {
            case iABC: {
                b = GETARG_B(i);
                c = GETARG_C(i);
                check(checkArgMode(pt, b, getBMode(op)));
                check(checkArgMode(pt, c, getCMode(op)));
                break;
            }
            case iABx: {
                b = GETARG_Bx(i);
                if (getBMode(op) == OpArgK) check(b < pt->sizek);
                break;
            }
            case iAsBx: {
                b = GETARG_sBx(i);
                if (getBMode(op) == OpArgR) {
                    int dest = pc + 1 + b;
                    check(0 <= dest && dest < pt->sizecode);
                    if (dest > 0) {
                        int j;
                        for (j = 0; j < dest; j++) {
                            Instruction d = pt->code[dest - 1 - j];
                            if (!(GET_OPCODE(d) == OP_SETLIST && GETARG_C(d) == 0)) break;
                        }
                        check((j & 1) == 0);
                    }
                }
                break;
            }
        }
        if (testAMode(op)) {
            if (a == reg) last = pc;
        }
        if (testTMode(op)) {
            check(pc + 2 < pt->sizecode);
            check(GET_OPCODE(pt->code[pc + 1]) == OP_JMP);
        }
        switch (op) {
            case OP_LOADBOOL: {
                if (c == 1) {
                    check(pc + 2 < pt->sizecode);
                    check(GET_OPCODE(pt->code[pc + 1]) != OP_SETLIST || GETARG_C(pt->code[pc + 1]) != 0);
                }
                break;
            }
            case OP_LOADNIL: {
                if (a <= reg && reg <= b)
                    last = pc;
                break;
            }
            case OP_GETUPVAL:
            case OP_SETUPVAL: {
                check(b < pt->nups);
                break;
            }
            case OP_GETGLOBAL:
            case OP_SETGLOBAL: {
                check(ttisstring(&pt->k[b]));
                break;
            }
            case OP_SELF: {
                checkreg(pt, a + 1);
                if (reg == a + 1) last = pc;
                break;
            }
            case OP_CONCAT: {
                check(b < c);
                break;
            }
            case OP_TFORLOOP: {
                check(c >= 1);
                checkreg(pt, a + 2 + c);
                if (reg >= a + 2) last = pc;
                break;
            }
            case OP_FORLOOP:
            case OP_FORPREP:
                checkreg(pt, a + 3);
            case OP_JMP: {
                int dest = pc + 1 + b;
                if (reg != NO_REG && pc < dest && dest <= lastpc)
                    pc += b;
                break;
            }
            case OP_CALL:
            case OP_TAILCALL: {
                if (b != 0) {
                    checkreg(pt, a + b - 1);
                }
                c--;
                if (c == -1) {
                    check(checkopenop(pt->code[pc + 1]));
                } else if (c != 0)
                    checkreg(pt, a + c - 1);
                if (reg >= a) last = pc;
                break;
            }
            case OP_RETURN: {
                b--;
                if (b > 0) checkreg(pt, a + b - 1);
                break;
            }
            case OP_SETLIST: {
                if (b > 0) checkreg(pt, a + b);
                if (c == 0) {
                    pc++;
                    check(pc < pt->sizecode - 1);
                }
                break;
            }
            case OP_CLOSURE: {
                int nup, j;
                check(b < pt->sizep);
                nup = pt->p[b]->nups;
                check(pc + nup < pt->sizecode);
                for (j = 1; j <= nup; j++) {
                    OpCode op1 = GET_OPCODE(pt->code[pc + j]);
                    check(op1 == OP_GETUPVAL || op1 == OP_MOVE);
                }
                if (reg != NO_REG)
                    pc += nup;
                break;
            }
            case OP_VARARG: {
                check((pt->is_vararg & VARARG_ISVARARG) && !(pt->is_vararg & VARARG_NEEDSARG));
                b--;
                if (b == -1) check(checkopenop(pt->code[pc + 1]));
                checkreg(pt, a + b - 1);
                break;
            }
            default:
                break;
        }
    }
    return pt->code[last];
}

int luaG_checkcode(const Proto* pt) {
    return (symbexec(pt, pt->sizecode, NO_REG) != 0);
}

static const char* kname(Proto* p, int c) {
    if (ISK(c) && ttisstring(&p->k[INDEXK(c)]))
        return svalue(&p->k[INDEXK(c)]);
    else
        return ldebugStrings + 0x30;
}

static const char* getobjname(lua_State* L, CallInfo* ci, int stackpos, const char** name) {
    if (isLua(ci)) {
        Proto* p = ci_func(ci)->l.p;
        int pc = currentpc(L, ci);
        Instruction i;
        *name = luaF_getlocalname(p, stackpos + 1, pc);
        if (*name)
            return ldebugStrings + 0x32;
        i = symbexec(p, pc, stackpos);
        switch (GET_OPCODE(i)) {
            case OP_GETGLOBAL: {
                int g = GETARG_Bx(i);
                *name = svalue(&p->k[g]);
                return ldebugStrings + 0x38;
            }
            case OP_MOVE: {
                int a = GETARG_A(i);
                int b = GETARG_B(i);
                if (b < a)
                    return getobjname(L, ci, b, name);
                break;
            }
            case OP_GETTABLE: {
                int k = GETARG_C(i);
                *name = kname(p, k);
                return ldebugStrings + 0x3F;
            }
            case OP_GETUPVAL: {
                int u = GETARG_B(i);
                *name = p->upvalues ? getstr(p->upvalues[u]) : (ldebugStrings + 0x30);
                return ldebugStrings + 0x45;
            }
            case OP_SELF: {
                int k = GETARG_C(i);
                *name = kname(p, k);
                return ldebugStrings + 0x4D;
            }
            default:
                break;
        }
    }
    return NULL;
}

static const char* getfuncname(lua_State* L, CallInfo* ci, const char** name) {
    Instruction i;
    if ((isLua(ci) && ci->tailcalls > 0) || !isLua(ci - 1))
        return NULL;
    ci--;
    i = ci_func(ci)->l.p->code[currentpc(L, ci)];
    if (GET_OPCODE(i) == OP_CALL || GET_OPCODE(i) == OP_TAILCALL || GET_OPCODE(i) == OP_TFORLOOP)
        return getobjname(L, ci, GETARG_A(i), name);
    else
        return NULL;
}

static int isinstack(CallInfo* ci, const TValue* o) {
    StkId p;
    for (p = ci->base; p < ci->top; p++)
        if (o == p) return 1;
    return 0;
}

void luaG_typeerror(lua_State* L, const TValue* o, const char* op) {
    const char* name = NULL;
    const char* t = luaT_typenames[ttype(o)];
    const char* kind = (isinstack(L->ci, o)) ?
        getobjname(L, L->ci, cast_int(o - L->base), &name) :
        NULL;
    if (kind)
        luaG_runerror(L, ldebugStrings + 0x54, op, kind, name, t);
    else
        luaG_runerror(L, ldebugStrings + 0x77, op, t);
}

void luaG_concaterror(lua_State* L, StkId p1, StkId p2) {
    if (ttisstring(p1) || ttype(p1) == LUA_TNUMBER) p1 = p2;
    luaG_typeerror(L, p1, ldebugStrings + 0x90);
}

void luaG_aritherror(lua_State* L, const TValue* p1, const TValue* p2) {
    TValue temp;
    if (luaV_tonumber_(p1, &temp) == NULL)
        p2 = p1;
    luaG_typeerror(L, p2, ldebugStrings + 0x9C);
}

int luaG_ordererror(lua_State* L, const TValue* p1, const TValue* p2) {
    const char* t1 = luaT_typenames[ttype(p1)];
    const char* t2 = luaT_typenames[ttype(p2)];
    if (t1[2] == t2[2])
        luaG_runerror(L, ldebugStrings + 0xB2, t1);
    else
        luaG_runerror(L, ldebugStrings + 0xD3, t1, t2);
    return 0;
}

void addinfo(lua_State* L, const char* msg) {
    CallInfo* ci = L->ci;
    if (isLua(ci)) {
        char buff[LUA_IDSIZE];
        int line = currentline(L, ci);
        luaO_chunkid(buff, getstr(getluaproto(ci)->source), LUA_IDSIZE);
        luaO_pushfstring(L, ldebugStrings + 0xF1, buff, line, msg);
    }
}

void luaG_errormsg(lua_State* L) {
    if (L->errfunc != 0) {
        StkId errfunc = restorestack(L, L->errfunc);
        if (!ttisfunction(errfunc)) luaD_throw(L, LUA_ERRERR);
        setobj2s(L, L->top, L->top - 1);
        setobj2s(L, L->top - 1, errfunc);
        incr_top(L);
        luaD_call(L, L->top - 2, 1);
    }
    luaD_throw(L, LUA_ERRRUN);
}

}
