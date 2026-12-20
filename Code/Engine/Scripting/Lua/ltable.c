typedef unsigned int size_t;
typedef unsigned char lu_byte;
typedef double lua_Number;

#define CommonHeader union GCObject *next; lu_byte tt; lu_byte marked

#define LUA_TNIL 0
#define LUA_TBOOLEAN 1
#define LUA_TLIGHTUSERDATA 2
#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_TTABLE 5
#define LUA_TDEADKEY 11

#define MAXBITS 26
#define MAXASIZE (1 << MAXBITS)
#define MAX_INT (0x7fffffff - 2)
#define MAX_SIZET ((size_t)(~(size_t)0) - 2)

#define WHITEBITS ((1 << 0) | (1 << 1))
#define BLACKBIT 2

typedef union GCObject GCObject;
union GCObject {
    struct {
        CommonHeader;
    } gch;
};

typedef struct TString {
    CommonHeader;
    lu_byte reserved;
    unsigned int hash;
    size_t len;
} TString;

typedef struct TValue {
    union {
        GCObject *gc;
        void *p;
        lua_Number n;
        int b;
    } value;
    int tt;
} TValue;

typedef TValue *StkId;

typedef struct Node Node;
struct Node {
    TValue i_val;
    struct {
        union {
            GCObject *gc;
            void *p;
            lua_Number n;
            int b;
        } value;
        int tt;
        Node *next;
    } i_key;
};

typedef struct Table Table;
struct Table {
    CommonHeader;
    lu_byte flags;
    lu_byte lsizenode;
    Table *metatable;
    TValue *array;
    Node *node;
    Node *lastfree;
    GCObject *gclist;
    int sizearray;
};

#define sizenode(t) (1 << (t)->lsizenode)
#define twoto(x) (1 << (x))
#define gnode(t, i) (&(t)->node[i])
#define gkey(n) ((TValue *)&(n)->i_key)
#define key2tval(n) ((const TValue *)&(n)->i_key)
#define gval(n) (&(n)->i_val)
#define gnext(n) ((n)->i_key.next)

#define lmod(s, size) ((int)((s) & ((size) - 1)))
#define hashpow2(t, n) (gnode(t, lmod((n), sizenode(t))))
#define hashstr(t, str) hashpow2(t, (str)->hash)
#define hashboolean(t, p) hashpow2(t, p)
#define hashmod(t, n) (gnode(t, ((n) % ((sizenode(t) - 1) | 1))))
#define hashpointer(t, p) hashmod(t, (unsigned int)(p))

#define ttype(o) ((o)->tt)
#define nvalue(o) ((o)->value.n)
#define bvalue(o) ((o)->value.b)
#define pvalue(o) ((o)->value.p)
#define gcvalue(o) ((o)->value.gc)
#define tsvalue(o) ((TString *)(o)->value.gc)
#define rawtsvalue(o) ((TString *)(o)->value.gc)

#define ttisnil(o) (ttype(o) == LUA_TNIL)
#define ttisnumber(o) (ttype(o) == LUA_TNUMBER)
#define ttisstring(o) (ttype(o) == LUA_TSTRING)

#define setnilvalue(obj) ((obj)->tt = LUA_TNIL)
#define setnvalue(obj, x) { TValue *i_o = (obj); i_o->value.n = (x); i_o->tt = LUA_TNUMBER; }
#define setsvalue(L, obj, x) { TValue *i_o = (obj); i_o->value.gc = (GCObject *)(x); i_o->tt = LUA_TSTRING; }
#define setobj(L, o1, o2) { const TValue *i_o2 = (o2); TValue *i_o1 = (o1); i_o1->value = i_o2->value; i_o1->tt = i_o2->tt; }
#define setobj2s setobj
#define setobjt2t setobj

#define iscollectable(o) (ttype(o) >= 4)
#define iswhite(x) ((x)->gch.marked & WHITEBITS)
#define isblack(x) ((x)->gch.marked & (1 << BLACKBIT))
#define obj2gco(v) ((GCObject *)(v))

#define cast(t, exp) ((t)(exp))
#define cast_num(i) ((lua_Number)(i))
#define cast_byte(i) ((lu_byte)(i))
#define luai_numeq(a, b) ((a) == (b))
#define luai_numisnan(a) (!((a) == (a)))
#define lua_number2int(i, d) ((i) = (int)(d))
#define numints (sizeof(lua_Number) / sizeof(int))

#define luaM_reallocvector(L, v, oldn, n, t) \
    ((v) = (t *)((size_t)((n) + 1) <= MAX_SIZET / sizeof(t) ? luaM_realloc_(L, v, (oldn) * sizeof(t), (n) * sizeof(t)) : luaM_toobig(L)))
#define luaM_newvector(L, n, t) \
    ((t *)((size_t)((n) + 1) <= MAX_SIZET / sizeof(t) ? luaM_realloc_(L, 0, 0, (n) * sizeof(t)) : luaM_toobig(L)))
#define luaM_new(L, t) ((t *)luaM_realloc_(L, 0, 0, sizeof(t)))
#define luaM_free(L, b) luaM_realloc_(L, (b), sizeof(*(b)), 0)
#define luaM_freearray(L, b, n, t) luaM_realloc_(L, (b), (n) * sizeof(t), 0)

#define luaC_barriert(L, t, v) { if (iscollectable(v) && iswhite(gcvalue(v)) && isblack(obj2gco(t))) luaC_barrierback(L, t); }

#define dummynode (&dummynode_)
static const Node dummynode_ = {
    {{0}, LUA_TNIL},
    {{0}, LUA_TNIL, 0}
};

#define luaO_nilobject (&luaO_nilobject_)
extern const TValue luaO_nilobject_;

void *memcpy(void *dst, const void *src, size_t n);
void *luaM_realloc_(void *L, void *block, size_t osize, size_t nsize);
void *luaM_toobig(void *L);
int luaO_log2(unsigned int x);
#define ceillog2(x) (luaO_log2((x) - 1) + 1)
int luaO_rawequalObj(const TValue *t1, const TValue *t2);
void luaG_runerror(void *L, const char *fmt, ...);
void luaC_link(void *L, GCObject *o, lu_byte tt);
void luaC_barrierback(void *L, Table *t);

TValue *luaH_setnum(void *L, Table *t, int key);
TValue *luaH_set(void *L, Table *t, const TValue *key);
const TValue *luaH_getstr(Table *t, TString *key);
const TValue *luaH_get(Table *t, const TValue *key);
const TValue *luaH_getnum(Table *t, int key);

#pragma dont_inline on

static Node *hashnum(const Table *t, lua_Number n) {
    unsigned int a[numints];
    int i;
    if (luai_numeq(n, 0))
        return gnode(t, 0);
    memcpy(a, &n, sizeof(a));
    for (i = 1; i < (int)numints; i++)
        a[0] += a[i];
    return hashmod(t, a[0]);
}

static Node *mainposition(const Table *t, const TValue *key) {
    switch (ttype(key)) {
        case LUA_TNUMBER:
            return hashnum(t, nvalue(key));
        case LUA_TSTRING:
            return hashstr(t, rawtsvalue(key));
        case LUA_TBOOLEAN:
            return hashboolean(t, bvalue(key));
        case LUA_TLIGHTUSERDATA:
            return hashpointer(t, pvalue(key));
        default:
            return hashpointer(t, gcvalue(key));
    }
}

static int arrayindex(const TValue *key) {
    if (ttisnumber(key)) {
        lua_Number n = nvalue(key);
        int k;
        lua_number2int(k, n);
        if (luai_numeq(cast_num(k), n))
            return k;
    }
    return -1;
}

int findindex(void *L, Table *t, StkId key) {
    int i;
    if (ttisnil(key)) return -1;
    i = arrayindex(key);
    if (0 < i && i <= t->sizearray)
        return i - 1;
    else {
        Node *n = mainposition(t, key);
        do {
            if (luaO_rawequalObj(key2tval(n), key) ||
                (ttype(gkey(n)) == LUA_TDEADKEY && iscollectable(key) &&
                 gcvalue(gkey(n)) == gcvalue(key))) {
                i = cast(int, n - gnode(t, 0));
                return i + t->sizearray;
            } else {
                n = gnext(n);
            }
        } while (n);
        luaG_runerror(L, "invalid key to 'next'");
        return 0;
    }
}

int luaH_next(void *L, Table *t, StkId key) {
    int i = findindex(L, t, key);
    for (i++; i < t->sizearray; i++) {
        if (!ttisnil(&t->array[i])) {
            setnvalue(key, cast_num(i + 1));
            setobj2s(L, key + 1, &t->array[i]);
            return 1;
        }
    }
    for (i -= t->sizearray; i < sizenode(t); i++) {
        if (!ttisnil(gval(gnode(t, i)))) {
            setobj2s(L, key, key2tval(gnode(t, i)));
            setobj2s(L, key + 1, gval(gnode(t, i)));
            return 1;
        }
    }
    return 0;
}

static int computesizes(int nums[], int *narray) {
    int i;
    int twotoi;
    int a = 0;
    int na = 0;
    int n = 0;
    for (i = 0, twotoi = 1; twotoi / 2 < *narray; i++, twotoi *= 2) {
        if (nums[i] > 0) {
            a += nums[i];
            if (a > twotoi / 2) {
                n = twotoi;
                na = a;
            }
        }
        if (a == *narray) break;
    }
    *narray = n;
    return na;
}

static int countint(const TValue *key, int *nums) {
    int k = arrayindex(key);
    if (0 < k && k <= MAXASIZE) {
        nums[ceillog2(k)]++;
        return 1;
    } else
        return 0;
}

static int numusearray(const Table *t, int *nums) {
    int lg;
    int ttlg;
    int ause = 0;
    int i = 1;
    for (lg = 0, ttlg = 1; lg <= MAXBITS; lg++, ttlg *= 2) {
        int lc = 0;
        int lim = ttlg;
        if (lim > t->sizearray) {
            lim = t->sizearray;
            if (i > lim)
                break;
        }
        for (; i <= lim; i++) {
            if (!ttisnil(&t->array[i - 1]))
                lc++;
        }
        nums[lg] += lc;
        ause += lc;
    }
    return ause;
}

static int numusehash(const Table *t, int *nums, int *pnasize) {
    int totaluse = 0;
    int ause = 0;
    int i = sizenode(t);
    while (i--) {
        Node *n = &t->node[i];
        if (!ttisnil(gval(n))) {
            ause += countint(key2tval(n), nums);
            totaluse++;
        }
    }
    *pnasize += ause;
    return totaluse;
}

static void setarrayvector(void *L, Table *t, int size) {
    int i;
    luaM_reallocvector(L, t->array, t->sizearray, size, TValue);
    for (i = t->sizearray; i < size; i++)
        setnilvalue(&t->array[i]);
    t->sizearray = size;
}

static void setnodevector(void *L, Table *t, int size) {
    int lsize;
    if (size == 0) {
        t->node = cast(Node *, dummynode);
        lsize = 0;
    } else {
        int i;
        lsize = ceillog2(size);
        if (lsize > MAXBITS)
            luaG_runerror(L, "table overflow");
        size = twoto(lsize);
        t->node = luaM_newvector(L, size, Node);
        for (i = 0; i < size; i++) {
            Node *n = gnode(t, i);
            gnext(n) = 0;
            setnilvalue(gkey(n));
            setnilvalue(gval(n));
        }
    }
    t->lsizenode = cast_byte(lsize);
    t->lastfree = gnode(t, size);
}

static void resize(void *L, Table *t, int nasize, int nhsize) {
    int i;
    int oldasize = t->sizearray;
    int oldhsize = t->lsizenode;
    Node *nold = t->node;
    if (nasize > oldasize)
        setarrayvector(L, t, nasize);
    setnodevector(L, t, nhsize);
    if (nasize < oldasize) {
        t->sizearray = nasize;
        for (i = nasize; i < oldasize; i++) {
            if (!ttisnil(&t->array[i])) {
                setobjt2t(L, luaH_setnum(L, t, i + 1), &t->array[i]);
            }
        }
        luaM_reallocvector(L, t->array, oldasize, nasize, TValue);
    }
    for (i = twoto(oldhsize) - 1; i >= 0; i--) {
        Node *old = nold + i;
        if (!ttisnil(gval(old))) {
            setobjt2t(L, luaH_set(L, t, key2tval(old)), gval(old));
        }
    }
    if (nold != dummynode)
        luaM_freearray(L, nold, twoto(oldhsize), Node);
}

void luaH_resizearray(void *L, Table *t, int nasize) {
    int nsize = (t->node == dummynode) ? 0 : sizenode(t);
    resize(L, t, nasize, nsize);
}

static void rehash(void *L, Table *t, const TValue *ek) {
    int nasize, na;
    int nums[MAXBITS + 1];
    int i;
    int totaluse;
    for (i = 0; i <= MAXBITS; i++) nums[i] = 0;
    nasize = numusearray(t, nums);
    totaluse = nasize;
    totaluse += numusehash(t, nums, &nasize);
    nasize += countint(ek, nums);
    totaluse++;
    na = computesizes(nums, &nasize);
    resize(L, t, nasize, totaluse - na);
}

Table *luaH_new(void *L, int narray, int nhash) {
    Table *t = luaM_new(L, Table);
    luaC_link(L, obj2gco(t), LUA_TTABLE);
    t->metatable = 0;
    t->flags = cast_byte(~0);
    t->array = 0;
    t->sizearray = 0;
    t->lsizenode = 0;
    t->node = cast(Node *, dummynode);
    setarrayvector(L, t, narray);
    setnodevector(L, t, nhash);
    return t;
}

void luaH_free(void *L, Table *t) {
    if (t->node != dummynode)
        luaM_freearray(L, t->node, sizenode(t), Node);
    luaM_freearray(L, t->array, t->sizearray, TValue);
    luaM_free(L, t);
}

static Node *getfreepos(Table *t) {
    while (t->lastfree-- > t->node) {
        if (ttisnil(gkey(t->lastfree)))
            return t->lastfree;
    }
    return 0;
}

static TValue *newkey(void *L, Table *t, const TValue *key) {
    Node *mp = mainposition(t, key);
    if (!ttisnil(gval(mp)) || mp == dummynode) {
        Node *othern;
        Node *n = getfreepos(t);
        if (n == 0) {
            rehash(L, t, key);
            return luaH_set(L, t, key);
        }
        othern = mainposition(t, key2tval(mp));
        if (othern != mp) {
            while (gnext(othern) != mp) othern = gnext(othern);
            gnext(othern) = n;
            *n = *mp;
            gnext(mp) = 0;
            setnilvalue(gval(mp));
        } else {
            gnext(n) = gnext(mp);
            gnext(mp) = n;
            mp = n;
        }
    }
    gkey(mp)->value = key->value;
    gkey(mp)->tt = key->tt;
    luaC_barriert(L, t, key);
    return gval(mp);
}

const TValue *luaH_getnum(Table *t, int key) {
    if (cast(unsigned int, key - 1) < cast(unsigned int, t->sizearray))
        return &t->array[key - 1];
    else {
        lua_Number nk = cast_num(key);
        Node *n = hashnum(t, nk);
        do {
            if (ttisnumber(gkey(n)) && luai_numeq(nvalue(gkey(n)), nk))
                return gval(n);
            else
                n = gnext(n);
        } while (n);
        return luaO_nilobject;
    }
}

const TValue *luaH_getstr(Table *t, TString *key) {
    Node *n = hashstr(t, key);
    do {
        if (ttisstring(gkey(n)) && rawtsvalue(gkey(n)) == key)
            return gval(n);
        else
            n = gnext(n);
    } while (n);
    return luaO_nilobject;
}

const TValue *luaH_get(Table *t, const TValue *key) {
    switch (ttype(key)) {
        case LUA_TNIL:
            return luaO_nilobject;
        case LUA_TSTRING:
            return luaH_getstr(t, rawtsvalue(key));
        case LUA_TNUMBER: {
            int k;
            lua_Number n = nvalue(key);
            lua_number2int(k, n);
            if (luai_numeq(cast_num(k), nvalue(key)))
                return luaH_getnum(t, k);
        }
        default: {
            Node *n = mainposition(t, key);
            do {
                if (luaO_rawequalObj(key2tval(n), key))
                    return gval(n);
                else
                    n = gnext(n);
            } while (n);
            return luaO_nilobject;
        }
    }
}

TValue *luaH_set(void *L, Table *t, const TValue *key) {
    const TValue *p = luaH_get(t, key);
    t->flags = 0;
    if (p != luaO_nilobject)
        return cast(TValue *, p);
    else {
        if (ttisnil(key)) luaG_runerror(L, "table index is nil");
        else if (ttisnumber(key) && luai_numisnan(nvalue(key)))
            luaG_runerror(L, "table index is NaN");
        return newkey(L, t, key);
    }
}

TValue *luaH_setnum(void *L, Table *t, int key) {
    const TValue *p = luaH_getnum(t, key);
    if (p != luaO_nilobject)
        return cast(TValue *, p);
    else {
        TValue k;
        setnvalue(&k, cast_num(key));
        return newkey(L, t, &k);
    }
}

TValue *luaH_setstr(void *L, Table *t, TString *key) {
    const TValue *p = luaH_getstr(t, key);
    if (p != luaO_nilobject)
        return cast(TValue *, p);
    else {
        TValue k;
        setsvalue(L, &k, key);
        return newkey(L, t, &k);
    }
}

static int unbound_search(Table *t, unsigned int j) {
    unsigned int i = j;
    j++;
    while (!ttisnil(luaH_getnum(t, j))) {
        i = j;
        j *= 2;
        if (j > cast(unsigned int, MAX_INT)) {
            i = 1;
            while (!ttisnil(luaH_getnum(t, i))) i++;
            return i - 1;
        }
    }
    while (j - i > 1) {
        unsigned int m = (i + j) / 2;
        if (ttisnil(luaH_getnum(t, m))) j = m;
        else i = m;
    }
    return i;
}

int luaH_getn(Table *t) {
    unsigned int j = t->sizearray;
    if (j > 0 && ttisnil(&t->array[j - 1])) {
        unsigned int i = 0;
        while (j - i > 1) {
            unsigned int m = (i + j) / 2;
            if (ttisnil(&t->array[m - 1])) j = m;
            else i = m;
        }
        return i;
    } else if (t->node == dummynode) {
        return j;
    } else {
        return unbound_search(t, j);
    }
}
