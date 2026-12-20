typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef double lua_Number;
typedef struct lua_State lua_State;
typedef struct global_State global_State;

#define NULL 0
#define LUA_TPROTO 9
#define WHITE0BIT 0
#define WHITE1BIT 1
#define WHITEBITS ((1 << WHITE0BIT) | (1 << WHITE1BIT))
#define setobj(L, obj1, obj2) { const TValue *o2 = (obj2); TValue *o1 = (obj1); o1->value = o2->value; o1->tt = o2->tt; }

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

#define CommonHeader union GCObject *next; lu_byte tt; lu_byte marked

typedef struct GCheader {
    CommonHeader;
} GCheader;

typedef struct TString {
    CommonHeader;
    lu_byte reserved;
    unsigned int hash;
    size_t len;
} TString;

typedef struct UpVal {
    CommonHeader;
    TValue *v;
    union {
        TValue value;
        struct {
            struct UpVal *prev;
            struct UpVal *next;
        } l;
    } u;
} UpVal;

typedef struct Proto {
    CommonHeader;
    TValue *k;
    unsigned int *code;
    struct Proto **p;
    int *lineinfo;
    void *locvars;
    TString **upvalues;
    TString *source;
    int sizeupvalues;
    int sizek;
    int sizecode;
    int sizelineinfo;
    int sizep;
    int sizelocvars;
    int linedefined;
    int lastlinedefined;
    union GCObject *gclist;
    lu_byte nups;
    lu_byte numparams;
    lu_byte is_vararg;
    lu_byte maxstacksize;
} Proto;

union GCObject {
    GCheader gch;
    TString ts;
    UpVal uv;
    Proto p;
};

struct global_State {
    char pad0[0x14];
    lu_byte currentwhite;
};

struct lua_State {
    CommonHeader;
    lu_byte status;
    TValue *top;
    TValue *base;
    global_State *l_G;
    char pad0[0x54];
    union GCObject *openupval;
    char pad1[0x14];
};

extern void unlinkupval(UpVal *uv);
extern void *luaM_realloc_(lua_State *L, void *block, size_t oldsize, size_t size);
extern void luaC_link(lua_State *L, union GCObject *o, lu_byte tt);
extern void luaC_linkupval(lua_State *L, UpVal *uv);

void luaF_freeupval(lua_State *L, UpVal *uv) {
    if (uv->v != &uv->u.value)
        unlinkupval(uv);
    luaM_realloc_(L, uv, sizeof(UpVal), 0);
}

void luaF_close(lua_State *L, TValue *level) {
    UpVal *uv;
    global_State *g = L->l_G;
    while (L->openupval != NULL && (uv = &L->openupval->uv)->v >= level) {
        union GCObject *o = (union GCObject *)uv;
        L->openupval = uv->next;
        if (((g->currentwhite ^ WHITEBITS) & (o->gch.marked & WHITEBITS)))
            luaF_freeupval(L, uv);
        else {
            unlinkupval(uv);
            setobj(L, &uv->u.value, uv->v);
            uv->v = &uv->u.value;
            luaC_linkupval(L, uv);
        }
    }
}

Proto *luaF_newproto(lua_State *L) {
    Proto *f = (Proto *)luaM_realloc_(L, NULL, 0, sizeof(Proto));
    luaC_link(L, (union GCObject *)f, LUA_TPROTO);
    f->k = NULL;
    f->sizek = 0;
    f->p = NULL;
    f->sizep = 0;
    f->code = NULL;
    f->sizecode = 0;
    f->sizelineinfo = 0;
    f->sizeupvalues = 0;
    f->nups = 0;
    f->upvalues = NULL;
    f->numparams = 0;
    f->is_vararg = 0;
    f->maxstacksize = 0;
    f->lineinfo = NULL;
    f->sizelocvars = 0;
    f->locvars = NULL;
    f->linedefined = 0;
    f->lastlinedefined = 0;
    f->source = NULL;
    return f;
}
