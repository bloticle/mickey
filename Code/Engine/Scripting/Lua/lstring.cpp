typedef unsigned int size_t;
typedef unsigned int lu_int32;
typedef unsigned char lu_byte;

#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked
#define LUA_TSTRING 4
#define LUA_TUSERDATA 7
#define GCSsweepstring 2
#define WHITEBITS 3
#define MAX_SIZET ((size_t)(~(size_t)0) - 2)
#define MAX_INT (0x7fffffff - 2)

union GCObject;
struct TString;
struct Udata;
struct Table;

struct GCheader {
    CommonHeader;
};

struct TString {
    struct {
        CommonHeader;
        lu_byte reserved;
        unsigned int hash;
        size_t len;
    } tsv;
};

struct Udata {
    struct {
        CommonHeader;
        Table* metatable;
        Table* env;
        size_t len;
    } uv;
    int dummy;
};

union GCObject {
    GCheader gch;
    TString ts;
    Udata u;
};

struct stringtable {
    GCObject** hash;
    lu_int32 nuse;
    int size;
};

struct global_State {
    stringtable strt;
    void* frealloc;
    void* ud;
    lu_byte currentwhite;
    lu_byte gcstate;
    char pad[0x70 - 0x16];
    GCObject* mainthread;
};

struct lua_State {
    CommonHeader;
    lu_byte status;
    void* top;
    void* base;
    global_State* l_G;
};

#define G(L) ((L)->l_G)
#define obj2gco(v) ((GCObject*)(v))
#define gco2ts(o) (&((o)->ts))
#define luaC_white(g) ((lu_byte)((g)->currentwhite & WHITEBITS))
#define lmod(s, size) ((int)((s) & ((size) - 1)))
#define luaM_malloc(L, t) luaM_realloc_(L, 0, 0, (t))
#define luaM_newvector(L, n, t) \
    ((t*)((size_t)((n) + 1) <= MAX_SIZET / sizeof(t) ? luaM_realloc_(L, 0, 0, (n) * sizeof(t)) : luaM_toobig(L)))
#define luaM_freearray(L, b, n, t) luaM_realloc_(L, (b), (n) * sizeof(t), 0)

extern "C" {
void* luaM_realloc_(lua_State* L, void* block, size_t oldsize, size_t size);
void* luaM_toobig(lua_State* L);
void* memcpy(void* dst, const void* src, size_t n);

#ifdef RANGE_LstringResize
#pragma dont_inline on
void luaS_resize(lua_State* L, int newsize) {
    GCObject** newhash;
    stringtable* tb;
    int i;
    if (G(L)->gcstate == GCSsweepstring)
        return;
    newhash = luaM_newvector(L, newsize, GCObject*);
    tb = &G(L)->strt;
    for (i = 0; i < newsize; i++) newhash[i] = 0;
    for (i = 0; i < tb->size; i++) {
        GCObject* p = tb->hash[i];
        while (p) {
            GCObject* next = p->gch.next;
            unsigned int h = gco2ts(p)->tsv.hash;
            int h1 = lmod(h, newsize);
            p->gch.next = newhash[h1];
            newhash[h1] = p;
            p = next;
        }
    }
    luaM_freearray(L, tb->hash, tb->size, GCObject*);
    tb->size = newsize;
    tb->hash = newhash;
}

TString* newlstr(lua_State* L, const char* str, size_t l, unsigned int h) {
    TString* ts;
    stringtable* tb;
    if (l + 1 > (MAX_SIZET - sizeof(TString)) / sizeof(char))
        luaM_toobig(L);
    ts = (TString*)luaM_malloc(L, (l + 1) * sizeof(char) + sizeof(TString));
    ts->tsv.len = l;
    ts->tsv.hash = h;
    ts->tsv.marked = luaC_white(G(L));
    ts->tsv.tt = LUA_TSTRING;
    ts->tsv.reserved = 0;
    memcpy(ts + 1, str, l * sizeof(char));
    ((char*)(ts + 1))[l] = '\0';
    tb = &G(L)->strt;
    h = lmod(h, tb->size);
    ts->tsv.next = tb->hash[h];
    tb->hash[h] = obj2gco(ts);
    tb->nuse++;
    if (tb->nuse > (lu_int32)tb->size && tb->size <= MAX_INT / 2)
        luaS_resize(L, tb->size * 2);
    return ts;
}
#endif

#ifdef RANGE_LstringUdata
#pragma dont_inline on
Udata* luaS_newudata(lua_State* L, size_t s, Table* e) {
    Udata* u;
    if (s > MAX_SIZET - sizeof(Udata))
        luaM_toobig(L);
    u = (Udata*)luaM_malloc(L, s + sizeof(Udata));
    u->uv.marked = luaC_white(G(L));
    u->uv.tt = LUA_TUSERDATA;
    u->uv.len = s;
    u->uv.metatable = 0;
    u->uv.env = e;
    u->uv.next = G(L)->mainthread->gch.next;
    G(L)->mainthread->gch.next = obj2gco(u);
    return u;
}
#endif
}
