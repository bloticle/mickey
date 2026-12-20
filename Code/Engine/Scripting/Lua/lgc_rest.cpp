typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef unsigned int lu_mem;
typedef unsigned int Instruction;

#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked

#define LUA_TSTRING 4
#define LUA_TTABLE 5
#define LUA_TFUNCTION 6
#define LUA_TUSERDATA 7
#define LUA_TTHREAD 8
#define LUA_TPROTO 9
#define LUA_TUPVAL 10

#define WHITE0BIT 0
#define WHITE1BIT 1
#define BLACKBIT 2
#define FINALIZEDBIT 3
#define KEYWEAKBIT 3
#define VALUEWEAKBIT 4
#define FIXEDBIT 5
#define SFIXEDBIT 6
#define WHITEBITS ((1 << WHITE0BIT) | (1 << WHITE1BIT))

#define resetbits(x, m) ((x) &= (lu_byte)~(m))
#define setbits(x, m) ((x) |= (m))
#define testbits(x, m) ((x) & (m))
#define bitmask(b) (1 << (b))
#define bit2mask(b1, b2) (bitmask(b1) | bitmask(b2))
#define resetbit(x, b) resetbits(x, bitmask(b))
#define setbit(x, b) setbits(x, bitmask(b))
#define testbit(x, b) testbits(x, bitmask(b))
#define set2bits(x, b1, b2) setbits(x, bit2mask(b1, b2))
#define reset2bits(x, b1, b2) resetbits(x, bit2mask(b1, b2))
#define test2bits(x, b1, b2) testbits(x, bit2mask(b1, b2))

#define iswhite(x) testbits((x)->gch.marked, WHITEBITS)
#define isblack(x) testbit((x)->gch.marked, BLACKBIT)
#define isgray(x) (!isblack(x) && !iswhite(x))
#define isdead(g, v) ((v)->gch.marked & otherwhite(g) & WHITEBITS)
#define changewhite(x) ((x)->gch.marked ^= WHITEBITS)
#define gray2black(x) setbit((x)->gch.marked, BLACKBIT)
#define black2gray(x) resetbit((x)->gch.marked, BLACKBIT)
#define otherwhite(g) ((g)->currentwhite ^ WHITEBITS)
#define luaC_white(g) ((lu_byte)((g)->currentwhite & WHITEBITS))
#define makewhite(g, x) ((x)->gch.marked = (lu_byte)(((x)->gch.marked & (lu_byte)~(bitmask(BLACKBIT) | WHITEBITS)) | luaC_white(g)))

#define ttype(o) ((o)->tt)
#define ttisnil(o) (ttype(o) == 0)
#define ttisstring(o) (ttype(o) == LUA_TSTRING)
#define ttisuserdata(o) (ttype(o) == LUA_TUSERDATA)
#define iscollectable(o) (ttype(o) >= LUA_TSTRING)
#define gcvalue(o) ((o)->value.gc)
#define rawtsvalue(o) (&(o)->value.gc->ts)
#define svalue(o) ((const char*)(rawtsvalue(o) + 1))
#define obj2gco(v) ((GCObject*)(v))

#define markobject(g, t) { if (iswhite(obj2gco(t))) reallymarkobject(g, obj2gco(t)); }
#define markvalue(g, o) { if (iscollectable(o) && iswhite(gcvalue(o))) reallymarkobject(g, gcvalue(o)); }
#define white2gray(x) reset2bits((x)->gch.marked, WHITE0BIT, WHITE1BIT)
#define stringmark(s) reset2bits((s)->tsv.marked, WHITE0BIT, WHITE1BIT)
#define isfinalized(u) testbit((u)->marked, FINALIZEDBIT)
#define markfinalized(u) setbit((u)->marked, FINALIZEDBIT)

#define KEYWEAK bitmask(KEYWEAKBIT)
#define VALUEWEAK bitmask(VALUEWEAKBIT)
#define sizenode(t) (1 << (t)->lsizenode)
#define sizeudata(u) (sizeof(Udata) + (u)->len)
#define sizestring(s) (sizeof(TString) + (s)->len + 1)
#define sizeCclosure(n) (cast(int, sizeof(CClosure)) + cast(int, sizeof(TValue)) * ((n) - 1))
#define sizeLclosure(n) (cast(int, sizeof(LClosure)) + cast(int, sizeof(UpVal*)) * ((n) - 1))
#define gnode(t, i) (&(t)->node[i])
#define gval(n) (&(n)->i_val)
#define gkey(n) ((TValue*)(&(n)->i_key))
#define setnilvalue(obj) ((obj)->tt = 0)
#define setobj2s(L, o1, o2) { TValue* io1 = (o1); const TValue* io2 = (o2); io1->value = io2->value; io1->tt = io2->tt; }
#define setuvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TUSERDATA; }
#define cast(t, exp) ((t)(exp))
#define MAX_LUMEM ((lu_mem)(~(lu_mem)0) - 2)
#define LUA_MINSTACK 20
#define BASIC_CI_SIZE 8
#define BASIC_STACK_SIZE (2 * LUA_MINSTACK)
#define LUAI_MAXCSTACK 8000
#define LUA_MAXCALLS 20000
#define LUA_BUFFERSIZE 32

#define TM_GC 2
#define TM_MODE 3

#define gfasttm(g, et, e) ((et) == 0 ? 0 : ((et)->flags & (1u << (e))) ? 0 : luaT_gettm(et, e, (g)->tmname[e]))
#define fasttm(l, et, e) gfasttm((l)->l_G, et, e)

union GCObject;
struct Table;

typedef union {
    GCObject* gc;
    void* p;
    double n;
    int b;
} Value;

struct TValue {
    Value value;
    int tt;
};
typedef TValue* StkId;

struct GCheader { CommonHeader; };

struct TString {
    union {
        double dummy;
        struct {
            CommonHeader;
            lu_byte reserved;
            unsigned int hash;
            size_t len;
        } tsv;
    };
};

struct Udata {
    union {
        double dummy;
        struct {
            CommonHeader;
            Table* metatable;
            Table* env;
            size_t len;
        } uv;
    };
};

struct Node {
    TValue i_val;
    struct {
        union { GCObject* gc; void* p; double n; int b; } value;
        int tt;
        Node* next;
    } i_key;
};

struct Table {
    CommonHeader;
    lu_byte flags;
    lu_byte lsizenode;
    Table* metatable;
    TValue* array;
    Node* node;
    Node* lastfree;
    GCObject* gclist;
    int sizearray;
};

struct LocVar {
    TString* varname;
    int startpc;
    int endpc;
};

struct Proto {
    CommonHeader;
    TValue* k;
    Instruction* code;
    Proto** p;
    int* lineinfo;
    LocVar* locvars;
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

struct UpVal {
    CommonHeader;
    TValue* v;
    union {
        TValue value;
        struct {
            UpVal* prev;
            UpVal* next;
        } l;
    } u;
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

struct stringtable {
    GCObject** hash;
    unsigned int nuse;
    int size;
};

struct Mbuffer {
    char* buffer;
    size_t n;
    size_t buffsize;
};

struct lua_State;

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
    Mbuffer buff;
    lu_mem GCthreshold;
    lu_mem totalbytes;
    lu_mem estimate;
    lu_mem gcdept;
    int gcpause;
    int gcstepmul;
    void* panic;
    TValue l_registry;
    lua_State* mainthread;
    char pad74[0x78 - 0x74];
    UpVal uvhead;
    Table* mt[9];
    TString* tmname[17];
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
    void* hook;
    TValue l_gt;
    TValue env;
    GCObject* openupval;
    GCObject* gclist;
    void* errorJmp;
    int errfunc;
    char pad78[0x80 - 0x78];
};

union GCObject {
    GCheader gch;
    TString ts;
    Udata u;
    Closure cl;
    Table h;
    Proto p;
    UpVal uv;
    lua_State th;
};

#define G(L) ((L)->l_G)
#define gco2ts(o) (&((o)->ts))
#define gco2u(o) (&((o)->u))
#define gco2cl(o) (&((o)->cl))
#define gco2h(o) (&((o)->h))
#define gco2p(o) (&((o)->p))
#define gco2uv(o) (&((o)->uv))
#define gco2th(o) (&((o)->th))
#define ngcotouv(o) ((o) ? &((o)->uv) : 0)

extern "C" {
char* strchr(const char*, int);
const TValue* luaT_gettm(Table*, int, TString*);
void removeentry(Node*);
void luaD_reallocCI(lua_State*, int);
void luaD_reallocstack(lua_State*, int);
void luaF_freeproto(lua_State*, Proto*);
void luaF_freeclosure(lua_State*, Closure*);
void luaF_freeupval(lua_State*, UpVal*);
void luaH_free(lua_State*, Table*);
void luaE_freethread(lua_State*, lua_State*);
void* luaM_realloc_(lua_State*, void*, size_t, size_t);
void luaS_resize(lua_State*, int);
void luaZ_resizebuffer_(lua_State*, Mbuffer*, size_t);
void luaD_call(lua_State*, StkId, int);
void reallymarkobject(global_State*, GCObject*);
int traversetable(global_State*, Table*);
void traverseproto(global_State*, Proto*);
void traverseclosure(global_State*, Closure*);
void traversestack(global_State*, lua_State*);
void checkstacksizes(lua_State*, StkId);
lu_mem propagatemark(global_State*);
int iscleared(const TValue*, int);
void freeobj(lua_State*, GCObject*);
GCObject** sweeplist(lua_State*, GCObject**, lu_mem);
}

#define luaM_freemem(L, b, s) luaM_realloc_(L, (b), (s), 0)
#define luaZ_resizebuffer(L, buff, size) luaZ_resizebuffer_(L, buff, size)
#define luaZ_sizebuffer(buff) ((buff)->buffsize)

extern "C" {

#ifdef RANGE_reallymarkobject
void reallymarkobject(global_State* g, GCObject* o) {
    white2gray(o);
    switch (o->gch.tt) {
    case LUA_TSTRING: {
        return;
    }
    case LUA_TUSERDATA: {
        Table* mt = gco2u(o)->uv.metatable;
        gray2black(o);
        if (mt) markobject(g, mt);
        markobject(g, gco2u(o)->uv.env);
        return;
    }
    case LUA_TUPVAL: {
        UpVal* uv = gco2uv(o);
        markvalue(g, uv->v);
        if (uv->v == &uv->u.value)
            gray2black(o);
        return;
    }
    case LUA_TFUNCTION: {
        gco2cl(o)->c.gclist = g->gray;
        g->gray = o;
        break;
    }
    case LUA_TTABLE: {
        gco2h(o)->gclist = g->gray;
        g->gray = o;
        break;
    }
    case LUA_TTHREAD: {
        gco2th(o)->gclist = g->gray;
        g->gray = o;
        break;
    }
    case LUA_TPROTO: {
        gco2p(o)->gclist = g->gray;
        g->gray = o;
        break;
    }
    default:
        break;
    }
}
#endif

#ifdef RANGE_marktmu
void marktmu(global_State* g) {
    GCObject* u = g->tmudata;
    if (u) {
        do {
            u = u->gch.next;
            makewhite(g, u);
            reallymarkobject(g, u);
        } while (u != g->tmudata);
    }
}
#endif

#ifdef RANGE_luaC_separateudata
size_t luaC_separateudata(lua_State* L, int all) {
    global_State* g = G(L);
    size_t deadmem = 0;
    GCObject** p = &g->mainthread->next;
    GCObject* curr;
    while ((curr = *p) != 0) {
        if (!(iswhite(curr) || all) || isfinalized(&gco2u(curr)->uv))
            p = &curr->gch.next;
        else if (fasttm(L, gco2u(curr)->uv.metatable, TM_GC) == 0) {
            markfinalized(&gco2u(curr)->uv);
            p = &curr->gch.next;
        } else {
            deadmem = deadmem + sizeudata(&gco2u(curr)->uv);
            markfinalized(&gco2u(curr)->uv);
            *p = curr->gch.next;
            if (g->tmudata == 0)
                g->tmudata = curr->gch.next = curr;
            else {
                curr->gch.next = g->tmudata->gch.next;
                g->tmudata->gch.next = curr;
                g->tmudata = curr;
            }
        }
    }
    return deadmem;
}
#endif

#ifdef RANGE_traversetable
int traversetable(global_State* g, Table* h) {
    int i;
    int weakkey = 0;
    int weakvalue = 0;
    const TValue* mode;
    if (h->metatable)
        markobject(g, h->metatable);
    mode = gfasttm(g, h->metatable, TM_MODE);
    if (mode && ttisstring(mode)) {
        const char* s = svalue(mode);
        weakkey = (strchr(s, 'k') != 0);
        weakvalue = (strchr(s, 'v') != 0);
        if (weakkey || weakvalue) {
            h->marked &= (lu_byte)~(KEYWEAK | VALUEWEAK);
            h->marked |= (lu_byte)((weakkey << KEYWEAKBIT) | (weakvalue << VALUEWEAKBIT));
            h->gclist = g->weak;
            g->weak = obj2gco(h);
        }
    }
    if (weakkey && weakvalue) return 1;
    if (!weakvalue) {
        i = h->sizearray;
        while (i--)
            markvalue(g, &h->array[i]);
    }
    i = sizenode(h);
    while (i--) {
        Node* n = gnode(h, i);
        if (ttisnil(gval(n)))
            removeentry(n);
        else {
            if (!weakkey) markvalue(g, gkey(n));
            if (!weakvalue) markvalue(g, gval(n));
        }
    }
    return weakkey || weakvalue;
}
#endif

#ifdef RANGE_traverseproto
void traverseproto(global_State* g, Proto* f) {
    int i;
    if (f->source) stringmark(f->source);
    for (i = 0; i < f->sizek; i++)
        markvalue(g, &f->k[i]);
    for (i = 0; i < f->sizeupvalues; i++) {
        if (f->upvalues[i])
            stringmark(f->upvalues[i]);
    }
    for (i = 0; i < f->sizep; i++) {
        if (f->p[i])
            markobject(g, f->p[i]);
    }
    for (i = 0; i < f->sizelocvars; i++) {
        if (f->locvars[i].varname)
            stringmark(f->locvars[i].varname);
    }
}
#endif

#ifdef RANGE_traverseclosure
void traverseclosure(global_State* g, Closure* cl) {
    markobject(g, cl->c.env);
    if (cl->c.isC) {
        int i;
        for (i = 0; i < cl->c.nupvalues; i++)
            markvalue(g, &cl->c.upvalue[i]);
    } else {
        int i;
        markobject(g, cl->l.p);
        for (i = 0; i < cl->l.nupvalues; i++)
            markobject(g, cl->l.upvals[i]);
    }
}
#endif

#ifdef RANGE_checkstacksizes
void checkstacksizes(lua_State* L, StkId max) {
    int ci_used = cast(int, L->ci - L->base_ci);
    int s_used = cast(int, max - L->stack);
    if (L->size_ci > LUA_MAXCALLS)
        return;
    if (4 * ci_used < L->size_ci && 2 * BASIC_CI_SIZE < L->size_ci)
        luaD_reallocCI(L, L->size_ci / 2);
    if (4 * s_used < L->stacksize && 2 * (BASIC_STACK_SIZE + 5) < L->stacksize)
        luaD_reallocstack(L, L->stacksize / 2);
}
#endif

#ifdef RANGE_traversestack
void traversestack(global_State* g, lua_State* l) {
    StkId o, lim;
    CallInfo* ci;
    markvalue(g, &l->l_gt);
    lim = l->top;
    for (ci = l->base_ci; ci <= l->ci; ci++) {
        if (lim < ci->top) lim = ci->top;
    }
    for (o = l->stack; o < l->top; o++)
        markvalue(g, o);
    for (; o <= lim; o++)
        setnilvalue(o);
    checkstacksizes(l, lim);
}
#endif

#ifdef RANGE_propagatemark
lu_mem propagatemark(global_State* g) {
    GCObject* o = g->gray;
    gray2black(o);
    switch (o->gch.tt) {
    case LUA_TTABLE: {
        Table* h = gco2h(o);
        g->gray = h->gclist;
        if (traversetable(g, h))
            black2gray(o);
        return sizeof(Table) + sizeof(TValue) * h->sizearray + sizeof(Node) * sizenode(h);
    }
    case LUA_TFUNCTION: {
        Closure* cl = gco2cl(o);
        g->gray = cl->c.gclist;
        traverseclosure(g, cl);
        return (cl->c.isC) ? sizeCclosure(cl->c.nupvalues) : sizeLclosure(cl->l.nupvalues);
    }
    case LUA_TTHREAD: {
        lua_State* th = gco2th(o);
        g->gray = th->gclist;
        th->gclist = g->grayagain;
        g->grayagain = o;
        black2gray(o);
        traversestack(g, th);
        return sizeof(lua_State) + sizeof(TValue) * th->stacksize + sizeof(CallInfo) * th->size_ci;
    }
    case LUA_TPROTO: {
        Proto* p = gco2p(o);
        g->gray = p->gclist;
        traverseproto(g, p);
        return sizeof(Proto) + sizeof(Instruction) * p->sizecode +
               sizeof(Proto*) * p->sizep + sizeof(TValue) * p->sizek +
               sizeof(int) * p->sizelineinfo + sizeof(LocVar) * p->sizelocvars +
               sizeof(TString*) * p->sizeupvalues;
    }
    default:
        return 0;
    }
}
#endif

#ifdef RANGE_propagateall
lu_mem propagateall(global_State* g) {
    lu_mem m = 0;
    while (g->gray) m += propagatemark(g);
    return m;
}
#endif

#ifdef RANGE_iscleared
int iscleared(const TValue* o, int iskey) {
    if (!iscollectable(o)) return 0;
    if (ttisstring(o)) {
        stringmark(rawtsvalue(o));
        return 0;
    }
    return iswhite(gcvalue(o)) || (ttisuserdata(o) && (!iskey && isfinalized(&gco2u(gcvalue(o))->uv)));
}
#endif

#ifdef RANGE_cleartable
void cleartable(GCObject* l) {
    while (l) {
        Table* h = gco2h(l);
        int i = h->sizearray;
        if (testbit(h->marked, VALUEWEAKBIT)) {
            while (i--) {
                TValue* o = &h->array[i];
                if (iscleared(o, 0))
                    setnilvalue(o);
            }
        }
        i = sizenode(h);
        while (i--) {
            Node* n = gnode(h, i);
            if (!ttisnil(gval(n)) && (iscleared(gkey(n), 1) || iscleared(gval(n), 0))) {
                setnilvalue(gval(n));
                removeentry(n);
            }
        }
        l = h->gclist;
    }
}
#endif

#ifdef RANGE_freeobj
void freeobj(lua_State* L, GCObject* o) {
    switch (o->gch.tt) {
    case LUA_TPROTO: luaF_freeproto(L, gco2p(o)); break;
    case LUA_TFUNCTION: luaF_freeclosure(L, gco2cl(o)); break;
    case LUA_TUPVAL: luaF_freeupval(L, gco2uv(o)); break;
    case LUA_TTABLE: luaH_free(L, gco2h(o)); break;
    case LUA_TTHREAD: luaE_freethread(L, gco2th(o)); break;
    case LUA_TSTRING: {
        G(L)->strt.nuse--;
        luaM_freemem(L, o, sizestring(&gco2ts(o)->tsv));
        break;
    }
    case LUA_TUSERDATA: {
        luaM_freemem(L, o, sizeudata(&gco2u(o)->uv));
        break;
    }
    default: break;
    }
}
#endif

#ifdef RANGE_sweeplist
GCObject** sweeplist(lua_State* L, GCObject** p, lu_mem count) {
    GCObject* curr;
    global_State* g = G(L);
    int deadmask = otherwhite(g);
    while ((curr = *p) != 0 && count-- > 0) {
        if (curr->gch.tt == LUA_TTHREAD)
            sweeplist(L, &gco2th(curr)->openupval, MAX_LUMEM);
        if ((curr->gch.marked ^ WHITEBITS) & deadmask) {
            makewhite(g, curr);
            p = &curr->gch.next;
        } else {
            *p = curr->gch.next;
            if (curr == g->rootgc)
                g->rootgc = curr->gch.next;
            freeobj(L, curr);
        }
    }
    return p;
}
#endif

#ifdef RANGE_checkSizes
void checkSizes(lua_State* L) {
    global_State* g = G(L);
    if (g->strt.nuse < cast(unsigned int, g->strt.size / 4) && g->strt.size > 32 * 2)
        luaS_resize(L, g->strt.size / 2);
    if (luaZ_sizebuffer(&g->buff) > LUA_BUFFERSIZE * 2) {
        size_t newsize = luaZ_sizebuffer(&g->buff) / 2;
        luaZ_resizebuffer(L, &g->buff, newsize);
    }
}
#endif

#ifdef RANGE_GCTM
void GCTM(lua_State* L) {
    global_State* g = G(L);
    GCObject* o = g->tmudata->gch.next;
    Udata* udata = &o->u;
    const TValue* tm;
    if (o == g->tmudata)
        g->tmudata = 0;
    else
        g->tmudata->gch.next = udata->uv.next;
    udata->uv.next = g->mainthread->next;
    g->mainthread->next = o;
    makewhite(g, o);
    tm = fasttm(L, udata->uv.metatable, TM_GC);
    if (tm != 0) {
        lu_byte oldah = L->allowhook;
        lu_mem oldt = g->GCthreshold;
        L->allowhook = 0;
        g->GCthreshold = 2 * g->totalbytes;
        setobj2s(L, L->top, tm);
        setuvalue(L, L->top + 1, udata);
        L->top += 2;
        luaD_call(L, L->top - 2, 0);
        L->allowhook = oldah;
        g->GCthreshold = oldt;
    }
}
#endif

}
