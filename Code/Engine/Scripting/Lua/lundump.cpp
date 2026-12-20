extern "C" {

typedef unsigned long size_t;
#define NULL 0
extern void* memcpy(void* dst, const void* src, size_t n);

#ifndef LUAI_FUNC
#define LUAI_FUNC
#endif

typedef unsigned int lu_int32;
typedef lu_int32 Instruction;
typedef unsigned char lu_byte;
typedef double lua_Number;

#define LUA_SIGNATURE "\033Lua"
#define LUAC_VERSION 0x51
#define LUAC_FORMAT 0
#define LUAC_HEADERSIZE 12

#define LUA_ERRSYNTAX 3
#define LUA_TNIL 0
#define LUA_TBOOLEAN 1
#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_TPROTO 9

#define LUAI_MAXCCALLS 200
#define MAX_SIZET ((size_t)(~(size_t)0) - 2)
#define MAX_INT (2147483647 - 2)

#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked

typedef struct GCObject GCObject;

struct GCObject {
    CommonHeader;
};

typedef union TString {
    double u_d;
    struct {
        CommonHeader;
        lu_byte reserved;
        unsigned int hash;
        size_t len;
    } tsv;
} TString;

typedef union Value {
    GCObject* gc;
    void* p;
    lua_Number n;
    int b;
} Value;

#define TValuefields Value value; int tt

typedef struct lua_TValue {
    TValuefields;
} TValue;

typedef TValue* StkId;

typedef struct LocVar {
    TString* varname;
    int startpc;
    int endpc;
} LocVar;

typedef struct Proto {
    CommonHeader;
    TValue* k;          /* 0x08 */
    Instruction* code;  /* 0x0C */
    struct Proto** p;   /* 0x10 */
    int* lineinfo;      /* 0x14 */
    LocVar* locvars;    /* 0x18 */
    TString** upvalues; /* 0x1C */
    TString* source;    /* 0x20 */
    int sizeupvalues;   /* 0x24 */
    int sizek;          /* 0x28 */
    int sizecode;       /* 0x2C */
    int sizelineinfo;   /* 0x30 */
    int sizep;          /* 0x34 */
    int sizelocvars;    /* 0x38 */
    int linedefined;    /* 0x3C */
    int lastlinedefined;/* 0x40 */
    GCObject* gclist;   /* 0x44 */
    lu_byte nups;       /* 0x48 */
    lu_byte numparams;  /* 0x49 */
    lu_byte is_vararg;  /* 0x4A */
    lu_byte maxstacksize;/* 0x4B */
} Proto;

typedef struct Zio ZIO;
typedef struct Mbuffer Mbuffer;

typedef struct lua_State {
    CommonHeader;
    StkId top;          /* 0x08 */
    char _pad0C[0x10];
    StkId stack_last;   /* 0x1C */
    char _pad20[0x14];
    unsigned short nCcalls; /* 0x34 */
} lua_State;

typedef struct {
    lua_State* L;
    ZIO* Z;
    Mbuffer* b;
    const char* name;
    int swap;
} LoadState;

#ifndef SYM_MEMCMP
#define SYM_MEMCMP fn_80014F40
#endif
#ifndef SYM_LUAO_PUSHFSTRING
#define SYM_LUAO_PUSHFSTRING fn_1_4086F4
#endif
#ifndef SYM_LUAD_THROW
#define SYM_LUAD_THROW fn_1_3FF3D8
#endif
#ifndef SYM_LUAZ_READ
#define SYM_LUAZ_READ fn_1_4161E8
#endif
#ifndef SYM_LUAZ_OPENSPACE
#define SYM_LUAZ_OPENSPACE fn_1_416298
#endif
#ifndef SYM_LUAS_NEWLSTR
#define SYM_LUAS_NEWLSTR fn_1_40CD2C
#endif
#ifndef SYM_LUAM_REALLOC
#define SYM_LUAM_REALLOC fn_1_406EF0
#endif
#ifndef SYM_LUAM_TOOBIG
#define SYM_LUAM_TOOBIG fn_1_406EC0
#endif
#ifndef SYM_LUAF_NEWPROTO
#define SYM_LUAF_NEWPROTO fn_1_401520
#endif
#ifndef SYM_LUAD_GROWSTACK
#define SYM_LUAD_GROWSTACK fn_1_3FF730
#endif
#ifndef SYM_LUAG_CHECKCODE
#define SYM_LUAG_CHECKCODE fn_1_3FEAF0
#endif

extern int SYM_MEMCMP(const void* a, const void* b, size_t n);
extern const char* SYM_LUAO_PUSHFSTRING(lua_State* L, const char* fmt, ...);
extern void SYM_LUAD_THROW(lua_State* L, int errcode);
extern size_t SYM_LUAZ_READ(ZIO* z, void* b, size_t n);
extern char* SYM_LUAZ_OPENSPACE(lua_State* L, Mbuffer* buff, size_t n);
extern TString* SYM_LUAS_NEWLSTR(lua_State* L, const char* str, size_t l);
extern void* SYM_LUAM_REALLOC(lua_State* L, void* block, size_t oldsize, size_t size);
extern void* SYM_LUAM_TOOBIG(lua_State* L);
extern Proto* SYM_LUAF_NEWPROTO(lua_State* L);
extern void SYM_LUAD_GROWSTACK(lua_State* L, int n);
extern int SYM_LUAG_CHECKCODE(const Proto* pt);

#define luaO_pushfstring SYM_LUAO_PUSHFSTRING
#define luaD_throw SYM_LUAD_THROW
#define luaZ_read SYM_LUAZ_READ
#define luaZ_openspace SYM_LUAZ_OPENSPACE
#define luaS_newlstr SYM_LUAS_NEWLSTR
#define luaS_newliteral(L, s) (luaS_newlstr(L, "" s, (sizeof(s) / sizeof(char)) - 1))
#define luaM_realloc_ SYM_LUAM_REALLOC
#define luaM_toobig SYM_LUAM_TOOBIG
#define luaF_newproto SYM_LUAF_NEWPROTO
#define luaD_growstack SYM_LUAD_GROWSTACK
#define luaG_checkcode SYM_LUAG_CHECKCODE

#define luaM_reallocv(L, b, on, n, e) \
    ((unsigned int)((n) + 1) <= MAX_SIZET / (e) ? \
     luaM_realloc_(L, (b), (on) * (e), (n) * (e)) : \
     luaM_toobig(L))
#define luaM_newvector(L, n, t) ((t*)luaM_reallocv(L, NULL, 0, n, sizeof(t)))

#define setnilvalue(obj) ((obj)->tt = LUA_TNIL)
#define setbvalue(obj, x) { TValue* i_o = (obj); i_o->value.b = (x); i_o->tt = LUA_TBOOLEAN; }
#define setnvalue(obj, x) { TValue* i_o = (obj); i_o->value.n = (x); i_o->tt = LUA_TNUMBER; }
#define setsvalue2n(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TSTRING; }
#define setptvalue2s(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TPROTO; }

#define luaD_checkstack(L, n) \
    if ((char*)L->stack_last - (char*)L->top <= (n) * (int)sizeof(TValue)) \
        luaD_growstack(L, n);
#define incr_top(L) { luaD_checkstack(L, 1); L->top++; }

#define IF(c, s) if (c) error(S, s)

static void error(LoadState* S, const char* why)
{
    luaO_pushfstring(S->L, "%s: %s in precompiled chunk", S->name, why);
    luaD_throw(S->L, LUA_ERRSYNTAX);
}

static void LoadBlock(LoadState* S, void* b, size_t size)
{
    if (luaZ_read(S->Z, b, size) != 0)
        error(S, "unexpected end");
}

static void LoadMem(LoadState* S, void* b, int n, size_t size)
{
    LoadBlock(S, b, n * size);
    if (S->swap) {
        char* p = (char*)b;
        char c;
        switch (size) {
        case 1:
            break;
        case 2:
            while (n--) {
                c = p[0]; p[0] = p[1]; p[1] = c;
                p += 2;
            }
            break;
        case 4:
            while (n--) {
                c = p[0]; p[0] = p[3]; p[3] = c;
                c = p[1]; p[1] = p[2]; p[2] = c;
                p += 4;
            }
            break;
        case 8:
            while (n--) {
                c = p[0]; p[0] = p[7]; p[7] = c;
                c = p[1]; p[1] = p[6]; p[6] = c;
                c = p[2]; p[2] = p[5]; p[5] = c;
                c = p[3]; p[3] = p[4]; p[4] = c;
                p += 8;
            }
            break;
        default:
            error(S, "bad size");
            break;
        }
    }
}

#define LoadVar(S, x) LoadMem(S, &x, 1, sizeof(x))
#define LoadVector(S, b, n, t) LoadMem(S, b, n, sizeof(t))

static int LoadChar(LoadState* S)
{
    char x;
    LoadVar(S, x);
    return x;
}

#define LoadByte(S) ((lu_byte)LoadChar(S))

static int LoadInt(LoadState* S)
{
    int x;
    LoadVar(S, x);
    IF(x < 0, "bad integer");
    return x;
}

static lua_Number LoadNumber(LoadState* S)
{
    lua_Number x;
    LoadVar(S, x);
    return x;
}

static TString* LoadString(LoadState* S)
{
    size_t size;
    LoadVar(S, size);
    if (size == 0)
        return NULL;
    else {
        char* s = luaZ_openspace(S->L, S->b, size);
        LoadBlock(S, s, size);
        return luaS_newlstr(S->L, s, size - 1);
    }
}

static void LoadCode(LoadState* S, Proto* f)
{
    int n = LoadInt(S);
    f->code = luaM_newvector(S->L, n, Instruction);
    f->sizecode = n;
    LoadVector(S, f->code, n, Instruction);
}

static Proto* LoadFunction(LoadState* S, TString* p);

static void LoadConstants(LoadState* S, Proto* f)
{
    int i, n;
    n = LoadInt(S);
    f->k = luaM_newvector(S->L, n, TValue);
    f->sizek = n;
    for (i = 0; i < n; i++) setnilvalue(&f->k[i]);
    for (i = 0; i < n; i++) {
        TValue* o = &f->k[i];
        int t = LoadChar(S);
        switch (t) {
        case LUA_TNIL:
            setnilvalue(o);
            break;
        case LUA_TBOOLEAN:
            setbvalue(o, LoadChar(S) != 0);
            break;
        case LUA_TNUMBER:
            setnvalue(o, LoadNumber(S));
            break;
        case LUA_TSTRING:
            setsvalue2n(S->L, o, LoadString(S));
            break;
        default:
            error(S, "bad constant");
            break;
        }
    }
    n = LoadInt(S);
    f->p = luaM_newvector(S->L, n, Proto*);
    f->sizep = n;
    for (i = 0; i < n; i++) f->p[i] = NULL;
    for (i = 0; i < n; i++) f->p[i] = LoadFunction(S, f->source);
}

static void LoadDebug(LoadState* S, Proto* f)
{
    int i, n;
    n = LoadInt(S);
    f->lineinfo = luaM_newvector(S->L, n, int);
    f->sizelineinfo = n;
    LoadVector(S, f->lineinfo, n, int);
    n = LoadInt(S);
    f->locvars = luaM_newvector(S->L, n, LocVar);
    f->sizelocvars = n;
    for (i = 0; i < n; i++) f->locvars[i].varname = NULL;
    for (i = 0; i < n; i++) {
        f->locvars[i].varname = LoadString(S);
        f->locvars[i].startpc = LoadInt(S);
        f->locvars[i].endpc = LoadInt(S);
    }
    n = LoadInt(S);
    f->upvalues = luaM_newvector(S->L, n, TString*);
    f->sizeupvalues = n;
    for (i = 0; i < n; i++) f->upvalues[i] = NULL;
    for (i = 0; i < n; i++) f->upvalues[i] = LoadString(S);
}

static Proto* LoadFunction(LoadState* S, TString* p)
{
    Proto* f;
    if (++S->L->nCcalls > LUAI_MAXCCALLS) error(S, "code too deep");
    f = luaF_newproto(S->L);
    setptvalue2s(S->L, S->L->top, f); incr_top(S->L);
    f->source = LoadString(S); if (f->source == NULL) f->source = p;
    f->linedefined = LoadInt(S);
    f->lastlinedefined = LoadInt(S);
    f->nups = LoadByte(S);
    f->numparams = LoadByte(S);
    f->is_vararg = LoadByte(S);
    f->maxstacksize = LoadByte(S);
    LoadCode(S, f);
    LoadConstants(S, f);
    LoadDebug(S, f);
    IF(!luaG_checkcode(f), "bad code");
    S->L->top--;
    S->L->nCcalls--;
    return f;
}

void luaU_header(char* h, char endian);

static void LoadHeader(LoadState* S)
{
    char h[LUAC_HEADERSIZE];
    char s[LUAC_HEADERSIZE];
    luaU_header(h, '=');
    LoadBlock(S, s, LUAC_HEADERSIZE);
    S->swap = (s[6] != h[6]); s[6] = h[6];
    IF(SYM_MEMCMP(h, s, LUAC_HEADERSIZE) != 0, "bad header");
}

Proto* luaU_undump(lua_State* L, ZIO* Z, Mbuffer* buff, const char* name)
{
    LoadState S;
    if (*name == '@' || *name == '=')
        S.name = name + 1;
    else if (*name == LUA_SIGNATURE[0])
        S.name = "binary string";
    else
        S.name = name;
    S.L = L;
    S.Z = Z;
    S.b = buff;
    LoadHeader(&S);
    return LoadFunction(&S, luaS_newliteral(L, "=?"));
}

void luaU_header(char* h, char target)
{
    int x = 1;
    char endian = (target == '=') ? *(char*)&x : ((target == '<') ? 1 : 0);
    memcpy(h, LUA_SIGNATURE, sizeof(LUA_SIGNATURE) - 1);
    h += sizeof(LUA_SIGNATURE) - 1;
    *h++ = (char)LUAC_VERSION;
    *h++ = (char)LUAC_FORMAT;
    *h++ = endian;
    *h++ = (char)sizeof(int);
    *h++ = (char)sizeof(size_t);
    *h++ = (char)sizeof(Instruction);
    *h++ = (char)sizeof(lua_Number);
    *h++ = (char)(((lua_Number)0.5) == 0);
}

} // extern "C"
