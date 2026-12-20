#pragma fp_contract on
typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef unsigned int Instruction;
typedef double lua_Number;
typedef int ptrdiff_t;

#define CommonHeader GCObject *next; lu_byte tt; lu_byte marked

#define LUA_TNIL        0
#define LUA_TBOOLEAN    1
#define LUA_TNUMBER     3
#define LUA_TSTRING     4

#define NO_JUMP (-1)
#define NO_REG  MAXARG_A

#define SIZE_C      9
#define SIZE_B      9
#define SIZE_Bx     (SIZE_C + SIZE_B)
#define SIZE_A      8
#define SIZE_OP     6

#define POS_OP      0
#define POS_A       (POS_OP + SIZE_OP)
#define POS_C       (POS_A + SIZE_A)
#define POS_B       (POS_C + SIZE_C)
#define POS_Bx      POS_C

#define MAXARG_Bx   ((1<<SIZE_Bx)-1)
#define MAXARG_sBx  (MAXARG_Bx>>1)
#define MAXARG_A    ((1<<SIZE_A)-1)
#define MAXARG_B    ((1<<SIZE_B)-1)
#define MAXARG_C    ((1<<SIZE_C)-1)

#define MASK1(n,p)  ((~((~(Instruction)0)<<(n)))<<(p))
#define MASK0(n,p)  (~MASK1(n,p))

#define GET_OPCODE(i)   (cast(OpCode, ((i)>>POS_OP) & MASK1(SIZE_OP,0)))
#define SET_OPCODE(i,o) ((i) = (((i)&MASK0(SIZE_OP,POS_OP)) | \
        ((cast(Instruction, o)<<POS_OP)&MASK1(SIZE_OP,POS_OP))))

#define GETARG_A(i)     (cast(int, ((i)>>POS_A) & MASK1(SIZE_A,0)))
#define SETARG_A(i,u)   ((i) = (((i)&MASK0(SIZE_A,POS_A)) | \
        ((cast(Instruction, u)<<POS_A)&MASK1(SIZE_A,POS_A))))

#define GETARG_B(i)     (cast(int, ((i)>>POS_B) & MASK1(SIZE_B,0)))
#define SETARG_B(i,b)   ((i) = (((i)&MASK0(SIZE_B,POS_B)) | \
        ((cast(Instruction, b)<<POS_B)&MASK1(SIZE_B,POS_B))))

#define GETARG_C(i)     (cast(int, ((i)>>POS_C) & MASK1(SIZE_C,0)))
#define SETARG_C(i,b)   ((i) = (((i)&MASK0(SIZE_C,POS_C)) | \
        ((cast(Instruction, b)<<POS_C)&MASK1(SIZE_C,POS_C))))

#define GETARG_Bx(i)    (cast(int, ((i)>>POS_Bx) & MASK1(SIZE_Bx,0)))
#define SETARG_Bx(i,b)  ((i) = (((i)&MASK0(SIZE_Bx,POS_Bx)) | \
        ((cast(Instruction, b)<<POS_Bx)&MASK1(SIZE_Bx,POS_Bx))))

#define GETARG_sBx(i)   (GETARG_Bx(i)-MAXARG_sBx)
#define SETARG_sBx(i,b) SETARG_Bx((i),cast(unsigned int, (b)+MAXARG_sBx))

#define CREATE_ABC(o,a,b,c) ((cast(Instruction, o)<<POS_OP) \
            | (cast(Instruction, a)<<POS_A) \
            | (cast(Instruction, b)<<POS_B) \
            | (cast(Instruction, c)<<POS_C))

#define CREATE_ABx(o,a,bc)  ((cast(Instruction, o)<<POS_OP) \
            | (cast(Instruction, a)<<POS_A) \
            | (cast(Instruction, bc)<<POS_Bx))

#define BITRK       (1 << (SIZE_B - 1))
#define ISK(x)      ((x) & BITRK)
#define INDEXK(r)   ((int)(r) & ~BITRK)
#define MAXINDEXRK  (BITRK - 1)
#define RKASK(x)    ((x) | BITRK)

#define cast(t, exp)    ((t)(exp))
#define cast_int(i)     cast(int, (i))
#define cast_byte(i)    cast(lu_byte, (i))
#define cast_num(i)     cast(lua_Number, (i))

#define MAX_INT     (2147483647 - 2)
#define MAXSTACK    250
#define LFIELDS_PER_FLUSH 50
#define LUAI_MAXVARS 200
#define LUAI_MAXUPVALUES 60

#define BLACKBIT    2
#define WHITE0BIT   0
#define WHITE1BIT   1
#define WHITEBITS   ((1<<WHITE0BIT) | (1<<WHITE1BIT))
#define testbits(x,m) ((x) & (m))
#define test2bits(x,b1,b2) testbits(x, (1<<(b1)) | (1<<(b2)))
#define iswhite(x)  test2bits((x)->gch.marked, WHITE0BIT, WHITE1BIT)
#define isblack(x)  testbits((x)->gch.marked, (1<<BLACKBIT))
#define iscollectable(o) (ttype(o) >= LUA_TSTRING)
#define ttype(o)    ((o)->tt)
#define nvalue(o)   ((o)->value.n)
#define bvalue(o)   ((o)->value.b)
#define gcvalue(o)  ((o)->value.gc)
#define obj2gco(v)  (cast(GCObject *, (v)))

#define setnvalue(obj,x) \
  { TValue *i_o=(obj); i_o->value.n=(x); i_o->tt=LUA_TNUMBER; }
#define setbvalue(obj,x) \
  { TValue *i_o=(obj); i_o->value.b=(x); i_o->tt=LUA_TBOOLEAN; }
#define setnilvalue(obj) ((obj)->tt=LUA_TNIL)
#define setsvalue(L,obj,x) \
  { TValue *i_o=(obj); i_o->value.gc=cast(GCObject *, (x)); i_o->tt=LUA_TSTRING; }
#define setobj(L,obj1,obj2) \
  { const TValue *o2=(obj2); TValue *o1=(obj1); \
    o1->value = o2->value; o1->tt = o2->tt; }

#define setobj2n setobj
#define setobjs2s setobj
#define setsvalue2n setsvalue

#define luaC_objbarrier(L,p,o) \
  { if (iswhite(obj2gco(o)) && isblack(obj2gco(p))) \
      luaC_barrierf(L,obj2gco(p),obj2gco(o)); }
#define luaC_barrier(L,p,v) { if (iscollectable(v) && iswhite(gcvalue(v)) && isblack(obj2gco(p))) \
    luaC_barrierf(L, obj2gco(p), gcvalue(v)); }

#define luaM_growvector(L,v,nelems,size,t,limit,e) \
          if ((nelems)+1 > (size)) \
            ((v)=cast(t *, luaM_growaux_(L,v,&(size),sizeof(t),limit,e)))

#define getcode(fs,e) ((fs)->f->code[(e)->u.s.info])
#define luaK_codeAsBx(fs,o,A,sBx) luaK_codeABx(fs,o,A,(sBx)+MAXARG_sBx)
#define luaK_setmultret(fs,e) luaK_setreturns(fs, e, -1)

#define luai_numadd(a,b)    ((a)+(b))
#define luai_numsub(a,b)    ((a)-(b))
#define luai_nummul(a,b)    ((a)*(b))
#define luai_numdiv(a,b)    ((a)/(b))
#define luai_nummod(a,b)    ((a) - floor((a)/(b))*(b))
#define luai_numpow(a,b)    (pow(a,b))
#define luai_numunm(a)      (-(a))
#define luai_numisnan(a)    (!((a)==(a)))

#define OpArgMask int
#define OpArgN 0
#define OpArgU 1
#define OpArgR 2
#define OpArgK 3
#define testTMode(m) (luaP_opmodes[m] & (1 << 7))

typedef enum {
    OP_MOVE,        /* 0 */
    OP_LOADK,       /* 1 */
    OP_LOADBOOL,    /* 2 */
    OP_LOADNIL,     /* 3 */
    OP_GETUPVAL,    /* 4 */
    OP_GETGLOBAL,   /* 5 */
    OP_GETTABLE,    /* 6 */
    OP_SETGLOBAL,   /* 7 */
    OP_SETUPVAL,    /* 8 */
    OP_SETTABLE,    /* 9 */
    OP_NEWTABLE,    /* 10 */
    OP_SELF,        /* 11 */
    OP_ADD,         /* 12 */
    OP_SUB,         /* 13 */
    OP_MUL,         /* 14 */
    OP_DIV,         /* 15 */
    OP_MOD,         /* 16 */
    OP_POW,         /* 17 */
    OP_UNM,         /* 18 */
    OP_NOT,         /* 19 */
    OP_LEN,         /* 20 */
    OP_CONCAT,      /* 21 */
    OP_JMP,         /* 22 */
    OP_EQ,          /* 23 */
    OP_LT,          /* 24 */
    OP_LE,          /* 25 */
    OP_TEST,        /* 26 */
    OP_TESTSET,     /* 27 */
    OP_CALL,        /* 28 */
    OP_TAILCALL,    /* 29 */
    OP_RETURN,      /* 30 */
    OP_FORLOOP,     /* 31 */
    OP_FORPREP,     /* 32 */
    OP_TFORLOOP,    /* 33 */
    OP_SETLIST,     /* 34 */
    OP_CLOSE,       /* 35 */
    OP_CLOSURE,     /* 36 */
    OP_VARARG,      /* 37 */
    OP_BAND,        /* 38 */
    OP_BOR,         /* 39 */
    OP_BXOR,        /* 40 */
    OP_SHL,         /* 41 */
    OP_SHR          /* 42 */
} OpCode;

typedef enum {
    VVOID,
    VNIL,
    VTRUE,
    VFALSE,
    VK,
    VKNUM,
    VLOCAL,
    VUPVAL,
    VGLOBAL,
    VINDEXED,
    VJMP,
    VRELOCABLE,
    VNONRELOC,
    VCALL,
    VVARARG
} expkind;

typedef struct expdesc {
    expkind k;
    union {
        struct { int info, aux; } s;
        lua_Number nval;
    } u;
    int t;
    int f;
} expdesc;

typedef enum BinOpr {
    OPR_BAND, OPR_BOR, OPR_BXOR, OPR_SHL, OPR_SHR,
    OPR_ADD, OPR_SUB, OPR_MUL, OPR_DIV, OPR_MOD, OPR_POW,
    OPR_CONCAT,
    OPR_NE, OPR_EQ,
    OPR_LT, OPR_LE, OPR_GT, OPR_GE,
    OPR_AND, OPR_OR,
    OPR_NOBINOPR
} BinOpr;

typedef enum UnOpr {
    OPR_MINUS, OPR_NOT, OPR_LEN, OPR_NOUNOPR
} UnOpr;

typedef union GCObject GCObject;

typedef struct GCheader {
    CommonHeader;
} GCheader;

typedef struct TString {
    CommonHeader;
    lu_byte reserved;
    unsigned int hash;
    size_t len;
} TString;

typedef union {
    GCObject *gc;
    void *p;
    lua_Number n;
    int b;
} Value;

typedef struct lua_TValue {
    Value value;
    int tt;
} TValue;

typedef struct Proto {
    CommonHeader;
    char pad0[2];
    TValue *k;          /* 0x08 */
    Instruction *code;  /* 0x0C */
    struct Proto **p;   /* 0x10 */
    int *lineinfo;      /* 0x14 */
    void *locvars;      /* 0x18 */
    TString **upvalues; /* 0x1C */
    TString *source;    /* 0x20 */
    int sizeupvalues;   /* 0x24 */
    int sizek;          /* 0x28 */
    int sizecode;       /* 0x2C */
    int sizelineinfo;   /* 0x30 */
    int sizep;          /* 0x34 */
    int sizelocvars;    /* 0x38 */
    int linedefined;    /* 0x3C */
    int lastlinedefined;/* 0x40 */
    GCObject *gclist;   /* 0x44 */
    lu_byte nups;       /* 0x48 */
    lu_byte numparams;  /* 0x49 */
    lu_byte is_vararg;  /* 0x4A */
    lu_byte maxstacksize;/* 0x4B */
} Proto;

union GCObject {
    GCheader gch;
    TString ts;
    Proto p;
};

typedef struct Table Table;
typedef struct lua_State lua_State;

typedef struct LexState {
    int current;
    int linenumber;
    int lastline;
    int t_token;
    char pad[0x24];
    void *fs;
    lua_State *L;
} LexState;

typedef struct FuncState {
    Proto *f;           /* 0x00 */
    Table *h;           /* 0x04 */
    struct FuncState *prev; /* 0x08 */
    LexState *ls;       /* 0x0C */
    lua_State *L;       /* 0x10 */
    void *bl;           /* 0x14 */
    int pc;             /* 0x18 */
    int lasttarget;     /* 0x1C */
    int jpc;            /* 0x20 */
    int freereg;        /* 0x24 */
    int nk;             /* 0x28 */
    int np;             /* 0x2C */
    int nlocvars;       /* 0x30 */
    short pad_34;       /* 0x34 */
    lu_byte nactvar;    /* 0x36 */
} FuncState;

extern const lu_byte luaP_opmodes[];
extern void luaX_syntaxerror(LexState *ls, const char *s);
extern void *luaM_growaux_(lua_State *L, void *block, int *size, size_t size_elem, int limit, const char *errormsg);
extern TValue *luaH_set(lua_State *L, Table *t, const TValue *key);
extern void luaC_barrierf(lua_State *L, GCObject *o, GCObject *v);
extern double floor(double x);
extern double pow(double x, double y);
#define abs(x) __abs(x)

int luaK_code(FuncState *fs, Instruction i, int line);
int luaK_codeABC(FuncState *fs, OpCode o, int a, int b, int c);
int luaK_codeABx(FuncState *fs, OpCode o, int a, unsigned int bc);
void luaK_patchtohere(FuncState *fs, int list);
void luaK_concat(FuncState *fs, int *l1, int l2);
void luaK_reserveregs(FuncState *fs, int n);
void luaK_dischargevars(FuncState *fs, expdesc *e);
void luaK_exp2nextreg(FuncState *fs, expdesc *e);
int luaK_exp2anyreg(FuncState *fs, expdesc *e);
void luaK_exp2val(FuncState *fs, expdesc *e);
int luaK_exp2RK(FuncState *fs, expdesc *e);
static void exp2reg(FuncState *fs, expdesc *e, int reg);

#define hasjumps(e) ((e)->t != (e)->f)

static int isnumeral(expdesc *e) {
    return (e->k == VKNUM && e->t == NO_JUMP && e->f == NO_JUMP);
}

void luaK_nil(FuncState *fs, int from, int n) {
    Instruction *previous;
    if (fs->pc > fs->lasttarget) {
        if (fs->pc == 0) {
            if (from >= fs->nactvar)
                return;
        }
        else {
            previous = &fs->f->code[fs->pc - 1];
            if (GET_OPCODE(*previous) == OP_LOADNIL) {
                int pfrom = GETARG_A(*previous);
                int pto = GETARG_B(*previous);
                if (pfrom <= from && from <= pto + 1) {
                    if (from + n - 1 > pto)
                        SETARG_B(*previous, from + n - 1);
                    return;
                }
            }
        }
    }
    luaK_codeABC(fs, OP_LOADNIL, from, from + n - 1, 0);
}

int luaK_jump(FuncState *fs) {
    int jpc = fs->jpc;
    int j;
    fs->jpc = NO_JUMP;
    j = luaK_codeAsBx(fs, OP_JMP, 0, NO_JUMP);
    luaK_concat(fs, &j, jpc);
    return j;
}

void luaK_ret(FuncState *fs, int first, int nret) {
    luaK_codeABC(fs, OP_RETURN, first, nret + 1, 0);
}

static int condjump(FuncState *fs, OpCode op, int A, int B, int C) {
    luaK_codeABC(fs, op, A, B, C);
    return luaK_jump(fs);
}

static void fixjump(FuncState *fs, int pc, int dest) {
    Instruction *jmp = &fs->f->code[pc];
    int offset = dest - (pc + 1);
    if (abs(offset) > MAXARG_sBx)
        luaX_syntaxerror(fs->ls, "control structure too long");
    SETARG_sBx(*jmp, offset);
}

int luaK_getlabel(FuncState *fs) {
    fs->lasttarget = fs->pc;
    return fs->pc;
}

static int getjump(FuncState *fs, int pc) {
    int offset = GETARG_sBx(fs->f->code[pc]);
    if (offset == NO_JUMP)
        return NO_JUMP;
    else
        return (pc + 1) + offset;
}

static Instruction *getjumpcontrol(FuncState *fs, int pc) {
    Instruction *pi = &fs->f->code[pc];
    if (pc >= 1 && testTMode(GET_OPCODE(*(pi - 1))))
        return pi - 1;
    else
        return pi;
}

static int need_value(FuncState *fs, int list) {
    for (; list != NO_JUMP; list = getjump(fs, list)) {
        Instruction i = *getjumpcontrol(fs, list);
        if (GET_OPCODE(i) != OP_TESTSET) return 1;
    }
    return 0;
}

static int patchtestreg(FuncState *fs, int node, int reg) {
    Instruction *i = getjumpcontrol(fs, node);
    if (GET_OPCODE(*i) != OP_TESTSET)
        return 0;
    if (reg != NO_REG && reg != GETARG_B(*i))
        SETARG_A(*i, reg);
    else
        *i = CREATE_ABC(OP_TEST, GETARG_B(*i), 0, GETARG_C(*i));
    return 1;
}

static void removevalues(FuncState *fs, int list) {
    for (; list != NO_JUMP; list = getjump(fs, list))
        patchtestreg(fs, list, NO_REG);
}

static void patchlistaux(FuncState *fs, int list, int vtarget, int reg, int dtarget) {
    while (list != NO_JUMP) {
        int next = getjump(fs, list);
        if (patchtestreg(fs, list, reg))
            fixjump(fs, list, vtarget);
        else
            fixjump(fs, list, dtarget);
        list = next;
    }
}

static void dischargejpc(FuncState *fs) {
    patchlistaux(fs, fs->jpc, fs->pc, NO_REG, fs->pc);
    fs->jpc = NO_JUMP;
}

void luaK_patchlist(FuncState *fs, int list, int target) {
    if (target == fs->pc)
        luaK_patchtohere(fs, list);
    else {
        patchlistaux(fs, list, target, NO_REG, target);
    }
}

void luaK_patchtohere(FuncState *fs, int list) {
    luaK_getlabel(fs);
    luaK_concat(fs, &fs->jpc, list);
}

void luaK_concat(FuncState *fs, int *l1, int l2) {
    if (l2 == NO_JUMP) return;
    else if (*l1 == NO_JUMP)
        *l1 = l2;
    else {
        int list = *l1;
        int next;
        while ((next = getjump(fs, list)) != NO_JUMP)
            list = next;
        fixjump(fs, list, l2);
    }
}

void luaK_checkstack(FuncState *fs, int n) {
    int newstack = fs->freereg + n;
    if (newstack > fs->f->maxstacksize) {
        if (newstack >= MAXSTACK)
            luaX_syntaxerror(fs->ls, "function or expression too complex");
        fs->f->maxstacksize = cast_byte(newstack);
    }
}

void luaK_reserveregs(FuncState *fs, int n) {
    luaK_checkstack(fs, n);
    fs->freereg += n;
}

static void freereg(FuncState *fs, int reg) {
    if (!ISK(reg) && reg >= fs->nactvar) {
        fs->freereg--;
    }
}

static void freeexp(FuncState *fs, expdesc *e) {
    if (e->k == VNONRELOC)
        freereg(fs, e->u.s.info);
}

static int addk(FuncState *fs, TValue *k, TValue *v) {
    lua_State *L = fs->L;
    TValue *idx = luaH_set(L, fs->h, k);
    Proto *f = fs->f;
    int oldsize = f->sizek;
    if (ttype(idx) == LUA_TNUMBER) {
        return cast_int(nvalue(idx));
    }
    else {
        setnvalue(idx, cast_num(fs->nk));
        luaM_growvector(L, f->k, fs->nk, f->sizek, TValue,
                        MAXARG_Bx, "constant table overflow");
        while (oldsize < f->sizek) setnilvalue(&f->k[oldsize++]);
        setobj(L, &f->k[fs->nk], v);
        luaC_barrier(L, f, v);
        return fs->nk++;
    }
}

int luaK_stringK(FuncState *fs, TString *s) {
    TValue o;
    setsvalue(fs->L, &o, s);
    return addk(fs, &o, &o);
}

int luaK_numberK(FuncState *fs, lua_Number r) {
    TValue o;
    setnvalue(&o, r);
    return addk(fs, &o, &o);
}

static int boolK(FuncState *fs, int b) {
    TValue o;
    setbvalue(&o, b);
    return addk(fs, &o, &o);
}

static int nilK(FuncState *fs) {
    TValue k, v;
    setnilvalue(&v);
    k.value.p = fs->h;
    k.tt = 5;
    return addk(fs, &k, &v);
}

void luaK_setreturns(FuncState *fs, expdesc *e, int nresults) {
    if (e->k == VCALL) {
        SETARG_C(getcode(fs, e), nresults + 1);
    }
    else if (e->k == VVARARG) {
        SETARG_B(getcode(fs, e), nresults + 1);
        SETARG_A(getcode(fs, e), fs->freereg);
        luaK_reserveregs(fs, 1);
    }
}

void luaK_setoneret(FuncState *fs, expdesc *e) {
    if (e->k == VCALL) {
        e->k = VNONRELOC;
        e->u.s.info = GETARG_A(getcode(fs, e));
    }
    else if (e->k == VVARARG) {
        SETARG_B(getcode(fs, e), 2);
        e->k = VRELOCABLE;
    }
}

void luaK_dischargevars(FuncState *fs, expdesc *e) {
    switch (e->k) {
        case VLOCAL: {
            e->k = VNONRELOC;
            break;
        }
        case VUPVAL: {
            e->u.s.info = luaK_codeABC(fs, OP_GETUPVAL, 0, e->u.s.info, 0);
            e->k = VRELOCABLE;
            break;
        }
        case VGLOBAL: {
            e->u.s.info = luaK_codeABx(fs, OP_GETGLOBAL, 0, e->u.s.info);
            e->k = VRELOCABLE;
            break;
        }
        case VINDEXED: {
            freereg(fs, e->u.s.aux);
            freereg(fs, e->u.s.info);
            e->u.s.info = luaK_codeABC(fs, OP_GETTABLE, 0, e->u.s.info, e->u.s.aux);
            e->k = VRELOCABLE;
            break;
        }
        case VVARARG:
        case VCALL: {
            luaK_setoneret(fs, e);
            break;
        }
        default: break;
    }
}

static int code_label(FuncState *fs, int A, int b, int jump) {
    luaK_getlabel(fs);
    return luaK_codeABC(fs, OP_LOADBOOL, A, b, jump);
}

static void discharge2reg(FuncState *fs, expdesc *e, int reg) {
    luaK_dischargevars(fs, e);
    switch (e->k) {
        case VNIL: {
            luaK_nil(fs, reg, 1);
            break;
        }
        case VFALSE: case VTRUE: {
            luaK_codeABC(fs, OP_LOADBOOL, reg, e->k == VTRUE, 0);
            break;
        }
        case VK: {
            luaK_codeABx(fs, OP_LOADK, reg, e->u.s.info);
            break;
        }
        case VKNUM: {
            luaK_codeABx(fs, OP_LOADK, reg, luaK_numberK(fs, e->u.nval));
            break;
        }
        case VRELOCABLE: {
            Instruction *pc = &getcode(fs, e);
            SETARG_A(*pc, reg);
            break;
        }
        case VNONRELOC: {
            if (reg != e->u.s.info)
                luaK_codeABC(fs, OP_MOVE, reg, e->u.s.info, 0);
            break;
        }
        default: {
            return;
        }
    }
    e->u.s.info = reg;
    e->k = VNONRELOC;
}

static void discharge2anyreg(FuncState *fs, expdesc *e) {
    if (e->k != VNONRELOC) {
        luaK_reserveregs(fs, 1);
        discharge2reg(fs, e, fs->freereg - 1);
    }
}

static void exp2reg(FuncState *fs, expdesc *e, int reg) {
    discharge2reg(fs, e, reg);
    if (e->k == VJMP)
        luaK_concat(fs, &e->t, e->u.s.info);
    if (hasjumps(e)) {
        int final;
        int p_f = NO_JUMP;
        int p_t = NO_JUMP;
        if (need_value(fs, e->t) || need_value(fs, e->f)) {
            int fj = (e->k == VJMP) ? NO_JUMP : luaK_jump(fs);
            p_f = code_label(fs, reg, 0, 1);
            p_t = code_label(fs, reg, 1, 0);
            luaK_patchtohere(fs, fj);
        }
        final = luaK_getlabel(fs);
        patchlistaux(fs, e->f, final, reg, p_f);
        patchlistaux(fs, e->t, final, reg, p_t);
    }
    e->f = e->t = NO_JUMP;
    e->u.s.info = reg;
    e->k = VNONRELOC;
}

void luaK_exp2nextreg(FuncState *fs, expdesc *e) {
    luaK_dischargevars(fs, e);
    freeexp(fs, e);
    luaK_reserveregs(fs, 1);
    exp2reg(fs, e, fs->freereg - 1);
}

int luaK_exp2anyreg(FuncState *fs, expdesc *e) {
    luaK_dischargevars(fs, e);
    if (e->k == VNONRELOC) {
        if (!hasjumps(e)) return e->u.s.info;
        if (e->u.s.info >= fs->nactvar) {
            exp2reg(fs, e, e->u.s.info);
            return e->u.s.info;
        }
    }
    luaK_exp2nextreg(fs, e);
    return e->u.s.info;
}

void luaK_exp2val(FuncState *fs, expdesc *e) {
    if (hasjumps(e))
        luaK_exp2anyreg(fs, e);
    else
        luaK_dischargevars(fs, e);
}

int luaK_exp2RK(FuncState *fs, expdesc *e) {
    luaK_exp2val(fs, e);
    switch (e->k) {
        case VKNUM:
        case VTRUE:
        case VFALSE:
        case VNIL: {
            if (fs->nk <= MAXINDEXRK) {
                e->u.s.info = (e->k == VNIL)  ? nilK(fs) :
                              (e->k == VKNUM) ? luaK_numberK(fs, e->u.nval) :
                                                boolK(fs, (e->k == VTRUE));
                e->k = VK;
                return RKASK(e->u.s.info);
            }
            else break;
        }
        case VK: {
            if (e->u.s.info <= MAXINDEXRK)
                return RKASK(e->u.s.info);
            else break;
        }
        default: break;
    }
    return luaK_exp2anyreg(fs, e);
}

void luaK_storevar(FuncState *fs, expdesc *var, expdesc *ex) {
    switch (var->k) {
        case VLOCAL: {
            freeexp(fs, ex);
            exp2reg(fs, ex, var->u.s.info);
            return;
        }
        case VUPVAL: {
            int e = luaK_exp2anyreg(fs, ex);
            luaK_codeABC(fs, OP_SETUPVAL, e, var->u.s.info, 0);
            break;
        }
        case VGLOBAL: {
            int e = luaK_exp2anyreg(fs, ex);
            luaK_codeABx(fs, OP_SETGLOBAL, e, var->u.s.info);
            break;
        }
        case VINDEXED: {
            int e = luaK_exp2RK(fs, ex);
            luaK_codeABC(fs, OP_SETTABLE, var->u.s.info, var->u.s.aux, e);
            break;
        }
        default: {
            break;
        }
    }
    freeexp(fs, ex);
}

void luaK_self(FuncState *fs, expdesc *e, expdesc *key) {
    int func;
    luaK_exp2anyreg(fs, e);
    freeexp(fs, e);
    func = fs->freereg;
    luaK_reserveregs(fs, 2);
    luaK_codeABC(fs, OP_SELF, func, e->u.s.info, luaK_exp2RK(fs, key));
    freeexp(fs, key);
    e->u.s.info = func;
    e->k = VNONRELOC;
}

static void invertjump(FuncState *fs, expdesc *e) {
    Instruction *pc = getjumpcontrol(fs, e->u.s.info);
    SETARG_A(*pc, !(GETARG_A(*pc)));
}

static int jumponcond(FuncState *fs, expdesc *e, int cond) {
    if (e->k == VRELOCABLE) {
        Instruction ie = getcode(fs, e);
        if (GET_OPCODE(ie) == OP_NOT) {
            fs->pc--;
            return condjump(fs, OP_TEST, GETARG_B(ie), 0, !cond);
        }
    }
    discharge2anyreg(fs, e);
    freeexp(fs, e);
    return condjump(fs, OP_TESTSET, NO_REG, e->u.s.info, cond);
}

void luaK_goiftrue(FuncState *fs, expdesc *e) {
    int pc;
    luaK_dischargevars(fs, e);
    switch (e->k) {
        case VK: case VKNUM: case VTRUE: {
            pc = NO_JUMP;
            break;
        }
        case VFALSE: {
            pc = luaK_jump(fs);
            break;
        }
        case VJMP: {
            invertjump(fs, e);
            pc = e->u.s.info;
            break;
        }
        default: {
            pc = jumponcond(fs, e, 0);
            break;
        }
    }
    luaK_concat(fs, &e->f, pc);
    luaK_patchtohere(fs, e->t);
    e->t = NO_JUMP;
}

static void luaK_goiffalse(FuncState *fs, expdesc *e) {
    int pc;
    luaK_dischargevars(fs, e);
    switch (e->k) {
        case VNIL: case VFALSE: {
            pc = NO_JUMP;
            break;
        }
        case VTRUE: {
            pc = luaK_jump(fs);
            break;
        }
        case VJMP: {
            pc = e->u.s.info;
            break;
        }
        default: {
            pc = jumponcond(fs, e, 1);
            break;
        }
    }
    luaK_concat(fs, &e->t, pc);
    luaK_patchtohere(fs, e->f);
    e->f = NO_JUMP;
}

static void codenot(FuncState *fs, expdesc *e) {
    luaK_dischargevars(fs, e);
    switch (e->k) {
        case VNIL: case VFALSE: {
            e->k = VTRUE;
            break;
        }
        case VK: case VKNUM: case VTRUE: {
            e->k = VFALSE;
            break;
        }
        case VJMP: {
            invertjump(fs, e);
            break;
        }
        case VRELOCABLE:
        case VNONRELOC: {
            discharge2anyreg(fs, e);
            freeexp(fs, e);
            e->u.s.info = luaK_codeABC(fs, OP_NOT, 0, e->u.s.info, 0);
            e->k = VRELOCABLE;
            break;
        }
        default: {
            break;
        }
    }
    { int temp = e->f; e->f = e->t; e->t = temp; }
    removevalues(fs, e->f);
    removevalues(fs, e->t);
}

void luaK_indexed(FuncState *fs, expdesc *t, expdesc *k) {
    t->u.s.aux = luaK_exp2RK(fs, k);
    t->k = VINDEXED;
}

static int constfolding(OpCode op, expdesc *e1, expdesc *e2) {
    lua_Number v1, v2, r;
    if (!isnumeral(e1) || !isnumeral(e2)) return 0;
    v1 = e1->u.nval;
    v2 = e2->u.nval;
    switch (op) {
        case OP_ADD: r = luai_numadd(v1, v2); break;
        case OP_SUB: r = luai_numsub(v1, v2); break;
        case OP_MUL: r = luai_nummul(v1, v2); break;
        case OP_DIV:
            if (v2 == 0) return 0;
            r = luai_numdiv(v1, v2); break;
        case OP_MOD:
            if (v2 == 0) return 0;
            r = luai_nummod(v1, v2); break;
        case OP_POW: r = luai_numpow(v1, v2); break;
        case OP_UNM: r = luai_numunm(v1); break;
        case OP_BAND: r = cast_num(cast(unsigned int, v1) & cast(unsigned int, v2)); break;
        case OP_BOR:  r = cast_num(cast(unsigned int, v1) | cast(unsigned int, v2)); break;
        case OP_BXOR: r = cast_num(cast(unsigned int, v1) ^ cast(unsigned int, v2)); break;
        case OP_SHL:  r = cast_num(cast(unsigned int, v1) << cast(unsigned int, v2)); break;
        case OP_SHR:  r = cast_num(cast(unsigned int, v1) >> cast(unsigned int, v2)); break;
        case OP_LEN: return 0;
        default: r = 0; break;
    }
    if (luai_numisnan(r)) return 0;
    e1->u.nval = r;
    return 1;
}

static void codearith(FuncState *fs, OpCode op, expdesc *e1, expdesc *e2) {
    if (constfolding(op, e1, e2))
        return;
    else {
        int o2 = (op != OP_UNM && op != OP_LEN) ? luaK_exp2RK(fs, e2) : 0;
        int o1 = luaK_exp2RK(fs, e1);
        if (o1 > o2) {
            freeexp(fs, e1);
            freeexp(fs, e2);
        }
        else {
            freeexp(fs, e2);
            freeexp(fs, e1);
        }
        e1->u.s.info = luaK_codeABC(fs, op, 0, o1, o2);
        e1->k = VRELOCABLE;
    }
}

static void codecomp(FuncState *fs, OpCode op, int cond, expdesc *e1, expdesc *e2) {
    int o1 = luaK_exp2RK(fs, e1);
    int o2 = luaK_exp2RK(fs, e2);
    freeexp(fs, e2);
    freeexp(fs, e1);
    if (cond == 0 && op != OP_EQ) {
        int temp;
        temp = o1; o1 = o2; o2 = temp;
        cond = 1;
    }
    e1->u.s.info = condjump(fs, op, cond, o1, o2);
    e1->k = VJMP;
}

void luaK_prefix(FuncState *fs, UnOpr op, expdesc *e) {
    expdesc e2;
    e2.t = e2.f = NO_JUMP; e2.k = VKNUM; e2.u.nval = 0;
    switch (op) {
        case OPR_MINUS: {
            if (!isnumeral(e))
                luaK_exp2anyreg(fs, e);
            codearith(fs, OP_UNM, e, &e2);
            break;
        }
        case OPR_NOT: codenot(fs, e); break;
        case OPR_LEN: {
            luaK_exp2anyreg(fs, e);
            codearith(fs, OP_LEN, e, &e2);
            break;
        }
        default: break;
    }
}

void luaK_infix(FuncState *fs, BinOpr op, expdesc *v) {
    switch (op) {
        case OPR_AND: {
            luaK_goiftrue(fs, v);
            break;
        }
        case OPR_OR: {
            luaK_goiffalse(fs, v);
            break;
        }
        case OPR_CONCAT: {
            luaK_exp2nextreg(fs, v);
            break;
        }
        case OPR_ADD: case OPR_SUB: case OPR_MUL: case OPR_DIV:
        case OPR_MOD: case OPR_POW: {
            if (!isnumeral(v)) luaK_exp2RK(fs, v);
            break;
        }
        default: {
            luaK_exp2RK(fs, v);
            break;
        }
    }
}

void luaK_posfix(FuncState *fs, BinOpr op, expdesc *e1, expdesc *e2) {
    switch (op) {
        case OPR_AND: {
            luaK_dischargevars(fs, e2);
            luaK_concat(fs, &e2->f, e1->f);
            *e1 = *e2;
            break;
        }
        case OPR_OR: {
            luaK_dischargevars(fs, e2);
            luaK_concat(fs, &e2->t, e1->t);
            *e1 = *e2;
            break;
        }
        case OPR_CONCAT: {
            luaK_exp2val(fs, e2);
            if (e2->k == VRELOCABLE && GET_OPCODE(getcode(fs, e2)) == OP_CONCAT) {
                freeexp(fs, e1);
                SETARG_B(getcode(fs, e2), e1->u.s.info);
                e1->k = VRELOCABLE; e1->u.s.info = e2->u.s.info;
            }
            else {
                luaK_exp2nextreg(fs, e2);
                codearith(fs, OP_CONCAT, e1, e2);
            }
            break;
        }
        case OPR_ADD: codearith(fs, OP_ADD, e1, e2); break;
        case OPR_SUB: codearith(fs, OP_SUB, e1, e2); break;
        case OPR_MUL: codearith(fs, OP_MUL, e1, e2); break;
        case OPR_DIV: codearith(fs, OP_DIV, e1, e2); break;
        case OPR_MOD: codearith(fs, OP_MOD, e1, e2); break;
        case OPR_POW: codearith(fs, OP_POW, e1, e2); break;
        case OPR_BAND: codearith(fs, OP_BAND, e1, e2); break;
        case OPR_BOR:  codearith(fs, OP_BOR, e1, e2); break;
        case OPR_BXOR: codearith(fs, OP_BXOR, e1, e2); break;
        case OPR_SHL:  codearith(fs, OP_SHL, e1, e2); break;
        case OPR_SHR:  codearith(fs, OP_SHR, e1, e2); break;
        case OPR_EQ: codecomp(fs, OP_EQ, 1, e1, e2); break;
        case OPR_NE: codecomp(fs, OP_EQ, 0, e1, e2); break;
        case OPR_LT: codecomp(fs, OP_LT, 1, e1, e2); break;
        case OPR_LE: codecomp(fs, OP_LE, 1, e1, e2); break;
        case OPR_GT: codecomp(fs, OP_LT, 0, e1, e2); break;
        case OPR_GE: codecomp(fs, OP_LE, 0, e1, e2); break;
        default: break;
    }
}

void luaK_fixline(FuncState *fs, int line) {
    fs->f->lineinfo[fs->pc - 1] = line;
}

int luaK_code(FuncState *fs, Instruction i, int line) {
    Proto *f = fs->f;
    dischargejpc(fs);
    luaM_growvector(fs->L, f->code, fs->pc, f->sizecode, Instruction,
                    MAX_INT, "code size overflow");
    f->code[fs->pc] = i;
    luaM_growvector(fs->L, f->lineinfo, fs->pc, f->sizelineinfo, int,
                    MAX_INT, "code size overflow");
    f->lineinfo[fs->pc] = line;
    return fs->pc++;
}

int luaK_codeABC(FuncState *fs, OpCode o, int a, int b, int c) {
    return luaK_code(fs, CREATE_ABC(o, a, b, c), fs->ls->lastline);
}

int luaK_codeABx(FuncState *fs, OpCode o, int a, unsigned int bc) {
    return luaK_code(fs, CREATE_ABx(o, a, bc), fs->ls->lastline);
}

void luaK_setlist(FuncState *fs, int base, int nelems, int tostore) {
    int c = (nelems - 1) / LFIELDS_PER_FLUSH + 1;
    int b = (tostore == -1) ? 0 : tostore;
    if (c <= MAXARG_C)
        luaK_codeABC(fs, OP_SETLIST, base, b, c);
    else {
        luaK_codeABC(fs, OP_SETLIST, base, b, 0);
        luaK_code(fs, cast(Instruction, c), fs->ls->lastline);
    }
    fs->freereg = base + 1;
}
