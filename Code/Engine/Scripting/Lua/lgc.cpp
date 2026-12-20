typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef unsigned int lu_mem;

#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked
#define GCSpause 0
#define GCSpropagate 1
#define GCSsweepstring 2
#define GCSfinalize 4
#define WHITEBITS 3
#define BLACKBIT 2
#define GCSTEPSIZE 1024u
#define MAX_LUMEM ((lu_mem)(~(lu_mem)0) - 2)
#define resetbits(x, m) ((x) &= (lu_byte)~(m))
#define setbits(x, m) ((x) |= (m))
#define testbits(x, m) ((x) & (m))
#define bitmask(b) (1 << (b))
#define iswhite(x) testbits((x)->gch.marked, WHITEBITS)
#define isblack(x) testbits((x)->gch.marked, bitmask(BLACKBIT))
#define isgray(x) (!isblack(x) && !iswhite(x))
#define black2gray(x) resetbits((x)->gch.marked, bitmask(BLACKBIT))
#define luaC_white(g) ((lu_byte)((g)->currentwhite & WHITEBITS))
#define ttype(o) ((o)->tt)
#define iscollectable(o) (ttype(o) >= 4)
#define gcvalue(o) ((o)->value.gc)
#define valiswhite(x) (iscollectable(x) && iswhite(gcvalue(x)))
#define obj2gco(v) ((GCObject*)(v))
#define luaC_barrier(L, p, v) { if (valiswhite(v) && isblack(obj2gco(p))) luaC_barrierf(L, obj2gco(p), gcvalue(v)); }

union GCObject;
struct TValue {
    union { GCObject* gc; void* p; double n; int b; } value;
    int tt;
};
struct GCheader { CommonHeader; };
struct Table {
    CommonHeader;
    lu_byte flags;
    lu_byte lsizenode;
    Table* metatable;
    TValue* array;
    void* node;
    void* lastfree;
    GCObject* gclist;
    int sizearray;
};
struct UpVal {
    CommonHeader;
    TValue* v;
};
union GCObject {
    GCheader gch;
    Table h;
    UpVal uv;
};
struct stringtable {
    GCObject** hash;
    unsigned int nuse;
    int size;
};
struct UpValMark {
    CommonHeader;
    TValue* v;
    union {
        TValue value;
        struct {
            UpValMark* prev;
            UpValMark* next;
        } l;
    } u;
};
struct global_State {
    stringtable strt;
    void* frealloc;
    void* ud;
    lu_byte currentwhite;
    lu_byte gcstate;
    int sweepstrgc;
    GCObject* rootgc;
    GCObject** sweepgc;
    GCObject* gray;
    GCObject* grayagain;
    GCObject* weak;
    GCObject* tmudata;
    char pad34[0x40 - 0x34];
    lu_mem GCthreshold;
    lu_mem totalbytes;
    lu_mem estimate;
    lu_mem gcdept;
    int gcpause;
    int gcstepmul;
    void* panic;
    TValue l_registry;
    void* mainthread;
    char pad74[0x78 - 0x74];
    UpValMark uvhead;
    void* mt[9];
    char padBC[0x100 - 0xBC];
    void (*gchook)(void*);
};
struct lua_State {
    CommonHeader;
    lu_byte status;
    TValue* top;
    TValue* base;
    global_State* l_G;
    char pad14[0x48 - 0x14];
    TValue l_gt;
};

#define G(L) ((L)->l_G)
#define setthreshold(g) ((g)->GCthreshold = ((g)->estimate / 100) * (g)->gcpause)
#define makewhite(g, x) ((x)->gch.marked = (lu_byte)(((x)->gch.marked & (lu_byte)~(bitmask(BLACKBIT) | WHITEBITS)) | luaC_white(g)))

extern "C" {
lu_mem singlestep(lua_State*);
void markroot(lua_State*);
void reallymarkobject(global_State*, GCObject*);
void luaC_barrierf(lua_State*, GCObject*, GCObject*);

#ifdef RANGE_LgcCore
#pragma dont_inline on
void luaC_step(lua_State* L) {
    global_State* g = G(L);
    int lim = (GCSTEPSIZE / 100) * g->gcstepmul;
    if (lim == 0)
        lim = (MAX_LUMEM - 1) / 2;
    g->gcdept += g->totalbytes - g->GCthreshold;
    do {
        lim -= singlestep(L);
        if (g->gcstate == GCSpause)
            break;
    } while (lim > 0);
    if (g->gcstate != GCSpause) {
        if (g->gcdept < GCSTEPSIZE)
            g->GCthreshold = g->totalbytes + GCSTEPSIZE;
        else {
            g->gcdept -= GCSTEPSIZE;
            g->GCthreshold = g->totalbytes;
        }
    } else {
        setthreshold(g);
    }
}

void luaC_fullgc(lua_State* L) {
    global_State* g = G(L);
    if (g->gcstate <= GCSpropagate) {
        g->sweepstrgc = 0;
        g->sweepgc = &g->rootgc;
        g->gray = 0;
        g->grayagain = 0;
        g->weak = 0;
        g->gcstate = GCSsweepstring;
    }
    while (g->gcstate != GCSfinalize) {
        singlestep(L);
    }
    markroot(L);
    while (g->gcstate != GCSpause) {
        singlestep(L);
    }
    setthreshold(g);
}

void luaC_barrierf(lua_State* L, GCObject* o, GCObject* v) {
    global_State* g = G(L);
    if (g->gcstate == GCSpropagate)
        reallymarkobject(g, v);
    else
        makewhite(g, o);
}

void luaC_barrierback(lua_State* L, Table* t) {
    global_State* g = G(L);
    GCObject* o = obj2gco(t);
    black2gray(o);
    t->gclist = g->grayagain;
    g->grayagain = o;
}

void luaC_link(lua_State* L, GCObject* o, lu_byte tt) {
    global_State* g = G(L);
    o->gch.next = g->rootgc;
    g->rootgc = o;
    o->gch.marked = luaC_white(g);
    o->gch.tt = tt;
}

void luaC_linkupval(lua_State* L, UpVal* uv) {
    global_State* g = G(L);
    GCObject* o = obj2gco(uv);
    o->gch.next = g->rootgc;
    g->rootgc = o;
    if (isgray(o)) {
        if (g->gcstate == GCSpropagate) {
            setbits(o->gch.marked, bitmask(BLACKBIT));
            luaC_barrier(L, uv, uv->v);
        } else {
            makewhite(g, o);
        }
    }
}
#endif

#define otherwhite(g) ((g)->currentwhite ^ WHITEBITS)
#define markobject(g, t) { if (iswhite(obj2gco(t))) reallymarkobject(g, obj2gco(t)); }
#define markvalue(g, o) { if (iscollectable(o) && iswhite(gcvalue(o))) reallymarkobject(g, gcvalue(o)); }

void markmt(global_State*);
lu_mem propagateall(global_State*);
size_t luaC_separateudata(lua_State*, int);
void marktmu(global_State*);
void cleartable(GCObject*);
void remarkupvals(global_State*);

#ifdef RANGE_LgcMark
#pragma dont_inline on
void markroot(lua_State* L) {
    global_State* g = L->l_G;
    g->gray = 0;
    g->grayagain = 0;
    g->weak = 0;
    markobject(g, g->mainthread);
    markvalue(g, &((lua_State*)g->mainthread)->l_gt);
    markvalue(g, &L->l_G->l_registry);
    markmt(g);
    if (L->l_G->gchook)
        L->l_G->gchook(L);
    g->gcstate = GCSpropagate;
}

void remarkupvals(global_State* g) {
    UpValMark* uv;
    for (uv = g->uvhead.u.l.next; uv != &g->uvhead; uv = uv->u.l.next) {
        if (isgray(obj2gco(uv)))
            markvalue(g, uv->v);
    }
}

void atomic(lua_State* L) {
    global_State* g = L->l_G;
    size_t udsize;
    remarkupvals(g);
    propagateall(g);
    g->gray = g->weak;
    g->weak = 0;
    markobject(g, L);
    markmt(g);
    if (L->l_G->gchook)
        L->l_G->gchook(L);
    propagateall(g);
    g->gray = g->grayagain;
    g->grayagain = 0;
    propagateall(g);
    udsize = luaC_separateudata(L, 0);
    marktmu(g);
    udsize += propagateall(g);
    cleartable(g->weak);
    g->currentwhite = (lu_byte)otherwhite(g);
    g->sweepstrgc = 0;
    g->sweepgc = &g->rootgc;
    g->gcstate = GCSsweepstring;
    g->estimate = g->totalbytes - udsize;
}
#endif

#define GCSsweep 3
#define SFIXEDBIT 6
#define GCSWEEPMAX 40
#define GCSWEEPCOST 10
#define GCFINALIZECOST 100
#define NUM_TAGS 9

void GCTM(lua_State*);
GCObject** sweeplist(lua_State*, GCObject**, lu_mem);
void markroot(lua_State*);
lu_mem propagatemark(global_State*);
void atomic(lua_State*);
void checkSizes(lua_State*);

#ifdef RANGE_LgcMisc
#pragma dont_inline on
void luaC_callGCTM(lua_State* L) {
    while (G(L)->tmudata)
        GCTM(L);
}

void luaC_freeall(lua_State* L) {
    global_State* g = G(L);
    int i;
    g->currentwhite = WHITEBITS | bitmask(SFIXEDBIT);
    sweeplist(L, &g->rootgc, MAX_LUMEM);
    for (i = 0; i < g->strt.size; i++)
        sweeplist(L, &g->strt.hash[i], MAX_LUMEM);
}

void markmt(global_State* g) {
    int i;
    for (i = 0; i < NUM_TAGS; i++)
        if (g->mt[i]) markobject(g, g->mt[i]);
}
#endif

#ifdef RANGE_LgcStep
#pragma dont_inline on
lu_mem singlestep(lua_State* L) {
    global_State* g = G(L);
    switch (g->gcstate) {
    case GCSpause: {
        markroot(L);
        return 0;
    }
    case GCSpropagate: {
        if (g->gray)
            return propagatemark(g);
        else {
            atomic(L);
            return 0;
        }
    }
    case GCSsweepstring: {
        lu_mem old = g->totalbytes;
        sweeplist(L, &g->strt.hash[g->sweepstrgc++], MAX_LUMEM);
        if (g->sweepstrgc >= g->strt.size)
            g->gcstate = GCSsweep;
        g->estimate -= old - g->totalbytes;
        return GCSWEEPCOST;
    }
    case GCSsweep: {
        lu_mem old = g->totalbytes;
        g->sweepgc = sweeplist(L, g->sweepgc, GCSWEEPMAX);
        if (*g->sweepgc == 0) {
            checkSizes(L);
            g->gcstate = GCSfinalize;
        }
        g->estimate -= old - g->totalbytes;
        return GCSWEEPMAX * GCSWEEPCOST;
    }
    case GCSfinalize: {
        if (g->tmudata) {
            GCTM(L);
            if (g->estimate > GCFINALIZECOST)
                g->estimate -= GCFINALIZECOST;
            return GCFINALIZECOST;
        } else {
            g->gcstate = GCSpause;
            g->gcdept = 0;
            return 0;
        }
    }
    default:
        return 0;
    }
}
#endif
}
