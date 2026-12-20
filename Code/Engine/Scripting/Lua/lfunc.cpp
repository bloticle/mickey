#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;

#define CommonHeader GCObject* next; unsigned char tt; unsigned char marked

struct GCObject {
    CommonHeader;
};

struct LuaTable;
struct Proto;
struct UpVal;

struct LuaValue {
    union {
        double number;
        void* pointer;
        GCObject* gc;
    } value;
    int type;
};

struct Closure {
    CommonHeader;
    unsigned char isC;
    unsigned char nupvalues;
    GCObject* gclist;
    LuaTable* env;
};

struct CClosure {
    CommonHeader;
    unsigned char isC;
    unsigned char nupvalues;
    GCObject* gclist;
    LuaTable* env;
    ScriptFunction f;
    LuaValue upvalue[1];
};

struct LClosure {
    CommonHeader;
    unsigned char isC;
    unsigned char nupvalues;
    GCObject* gclist;
    LuaTable* env;
    Proto* p;
    UpVal* upvals[1];
};

struct UpVal {
    CommonHeader;
    LuaValue* v;
    union {
        LuaValue value;
        struct {
            UpVal* prev;
            UpVal* next;
        } l;
    } u;
};

struct Proto {
    CommonHeader;
    char pad06[2];
    void* k;
    void* code;
    Proto** p;
    int* lineinfo;
    void* locvars;
    void* upvalues;
    void* source;
    int sizeupvalues;
    int sizek;
    int sizecode;
    int sizelineinfo;
    int sizep;
    int sizelocvars;
    int linedefined;
    int lastlinedefined;
    GCObject* gclist;
    unsigned char nups;
    unsigned char numparams;
    unsigned char is_vararg;
    unsigned char maxstacksize;
};

struct LuaGlobals {
    char fields[0x14];
    unsigned char currentwhite;
    char fields1[0x78 - 0x15];
    UpVal uvhead;
};

struct ScriptState {
    char fields[0x10];
    LuaGlobals* l_G;
    char fields1[0x68 - 0x14];
    GCObject* openupval;
};

#define LUA_TFUNCTION 6
#define LUA_TPROTO 9
#define LUA_TUPVAL 10
#define WHITEBITS 3
#define luaC_white(g) ((unsigned char)((g)->currentwhite & WHITEBITS))
#define otherwhite(g) ((g)->currentwhite ^ WHITEBITS)
#define isdead(g, v) ((v)->marked & otherwhite(g) & WHITEBITS)
#define changewhite(x) ((x)->marked ^= WHITEBITS)
#define sizeCclosure(n) ((int)sizeof(CClosure) + (int)sizeof(LuaValue) * ((n) - 1))
#define sizeLclosure(n) ((int)sizeof(LClosure) + (int)sizeof(UpVal*) * ((n) - 1))

extern "C" {
void* luaM_realloc_(ScriptState*, void*, size_t, size_t);
void luaC_link(ScriptState*, GCObject*, unsigned char);
void luaC_linkupval(ScriptState*, UpVal*);
void unlinkupval(UpVal*);
void luaF_freeupval(ScriptState*, UpVal*);

#ifdef RANGE_LfuncCore
#pragma dont_inline on
CClosure* luaF_newCclosure(ScriptState* L, int nelems, LuaTable* e) {
    CClosure* c = (CClosure*)luaM_realloc_(L, 0, 0, sizeCclosure(nelems));
    luaC_link(L, (GCObject*)c, LUA_TFUNCTION);
    c->isC = 1;
    c->env = e;
    c->nupvalues = (unsigned char)nelems;
    return c;
}

LClosure* luaF_newLclosure(ScriptState* L, int nelems, LuaTable* e) {
    LClosure* c = (LClosure*)luaM_realloc_(L, 0, 0, sizeLclosure(nelems));
    luaC_link(L, (GCObject*)c, LUA_TFUNCTION);
    c->isC = 0;
    c->env = e;
    c->nupvalues = (unsigned char)nelems;
    while (nelems--) c->upvals[nelems] = 0;
    return c;
}

UpVal* luaF_newupval(ScriptState* L) {
    UpVal* uv = (UpVal*)luaM_realloc_(L, 0, 0, sizeof(UpVal));
    luaC_link(L, (GCObject*)uv, LUA_TUPVAL);
    uv->v = &uv->u.value;
    uv->v->type = 0;
    return uv;
}

UpVal* luaF_findupval(ScriptState* L, LuaValue* level) {
    LuaGlobals* g = L->l_G;
    GCObject** pp = &L->openupval;
    UpVal* p;
    UpVal* uv;
    while (*pp != 0 && (p = (UpVal*)*pp)->v >= level) {
        if (p->v == level) {
            if (isdead(g, (GCObject*)p))
                changewhite((GCObject*)p);
            return p;
        }
        pp = &p->next;
    }
    uv = (UpVal*)luaM_realloc_(L, 0, 0, sizeof(UpVal));
    uv->tt = LUA_TUPVAL;
    uv->marked = luaC_white(g);
    uv->v = level;
    uv->next = *pp;
    *pp = (GCObject*)uv;
    uv->u.l.prev = &g->uvhead;
    uv->u.l.next = g->uvhead.u.l.next;
    uv->u.l.next->u.l.prev = uv;
    g->uvhead.u.l.next = uv;
    return uv;
}
#endif

#define LUA_TDEADKEY 11
struct TStringTail {
    CommonHeader;
    unsigned char reserved;
    unsigned int hash;
    unsigned int len;
};
struct LocVarTail {
    TStringTail* varname;
    int startpc;
    int endpc;
};
struct ProtoTail {
    CommonHeader;
    void* k;
    unsigned int* code;
    ProtoTail** p;
    int* lineinfo;
    LocVarTail* locvars;
    TStringTail** upvalues;
    TStringTail* source;
    int sizeupvalues;
    int sizek;
    int sizecode;
    int sizelineinfo;
    int sizep;
    int sizelocvars;
    char pad3C[0x4C - 0x3C];
};
struct NodeTail {
    LuaValue i_val;
    struct {
        union { GCObject* gc; void* p; double n; int b; } value;
        int tt;
        NodeTail* next;
    } i_key;
};

#ifdef RANGE_LfuncTail
#pragma dont_inline on
void luaF_freeproto(ScriptState* L, ProtoTail* f) {
    luaM_realloc_(L, f->code, f->sizecode * sizeof(unsigned int), 0);
    luaM_realloc_(L, f->p, f->sizep * sizeof(ProtoTail*), 0);
    luaM_realloc_(L, f->k, f->sizek * sizeof(LuaValue), 0);
    luaM_realloc_(L, f->lineinfo, f->sizelineinfo * sizeof(int), 0);
    luaM_realloc_(L, f->locvars, f->sizelocvars * sizeof(LocVarTail), 0);
    luaM_realloc_(L, f->upvalues, f->sizeupvalues * sizeof(TStringTail*), 0);
    luaM_realloc_(L, f, sizeof(ProtoTail), 0);
}

void luaF_freeclosure(ScriptState* L, CClosure* c) {
    int size = c->isC ? (0x28 + 0x10 * (c->nupvalues - 1)) : (0x18 + 0x04 * (c->nupvalues - 1));
    luaM_realloc_(L, c, size, 0);
}

const char* luaF_getlocalname(const ProtoTail* f, int local_number, int pc) {
    int i;
    for (i = 0; i < f->sizelocvars && f->locvars[i].startpc <= pc; i++) {
        if (pc < f->locvars[i].endpc) {
            local_number--;
            if (local_number == 0)
                return (const char*)(f->locvars[i].varname + 1);
        }
    }
    return 0;
}

void removeentry(NodeTail* n) {
    if (n->i_key.tt >= 4)
        n->i_key.tt = LUA_TDEADKEY;
}
#endif
}
