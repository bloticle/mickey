typedef unsigned int size_t;
typedef unsigned char lu_byte;
#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked
#define LUA_TTABLE 5

union GCObject;
struct TValue {
    union { GCObject* gc; void* p; double n; int b; } value;
    int tt;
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
#define obj2gco(v) ((GCObject*)(v))
#define sizenode(t) (1 << (t)->lsizenode)
#define dummynode (&luaO_nilobject_or_dummy)
#define luaM_new(L, t) ((t*)luaM_realloc_(L, 0, 0, sizeof(t)))
#define luaM_free(L, b) luaM_realloc_(L, (b), sizeof(*(b)), 0)
#define luaM_freearray(L, b, n, t) luaM_realloc_(L, (b), (n) * sizeof(t), 0)

extern "C" {
extern const Node luaO_nilobject_or_dummy;
void* luaM_realloc_(void*, void*, size_t, size_t);
void luaC_link(void*, GCObject*, lu_byte);
void setarrayvector(void*, Table*, int);
void setnodevector(void*, Table*, int);

#ifdef RANGE_LtableCore
#pragma dont_inline on
Table* luaH_new(void* L, int narray, int nhash) {
    Table* t = luaM_new(L, Table);
    luaC_link(L, obj2gco(t), LUA_TTABLE);
    t->metatable = 0;
    t->flags = (lu_byte)(~0);
    t->array = 0;
    t->sizearray = 0;
    t->lsizenode = 0;
    t->node = (Node*)dummynode;
    setarrayvector(L, t, narray);
    setnodevector(L, t, nhash);
    return t;
}

void luaH_free(void* L, Table* t) {
    if (t->node != dummynode)
        luaM_freearray(L, t->node, sizenode(t), Node);
    luaM_freearray(L, t->array, t->sizearray, TValue);
    luaM_free(L, t);
}

Node* getfreepos(Table* t) {
    while (t->lastfree-- > t->node) {
        if (t->lastfree->i_key.tt == 0)
            return t->lastfree;
    }
    return 0;
}
#endif

#define LUA_TNIL 0
#define LUA_TNUMBER 3
#define LUA_TSTRING 4

struct TString {
    CommonHeader;
    lu_byte reserved;
    unsigned int hash;
    unsigned int len;
};
#define lmod(s, size) ((int)((s) & ((size) - 1)))
#define hashstr(t, str) (&(t)->node[lmod((str)->hash, sizenode(t))])
#define gkey(n) ((const TValue*)&(n)->i_key)
#define gval(n) (&(n)->i_val)
#define gnext(n) ((n)->i_key.next)
#define ttype(o) ((o)->tt)
#define nvalue(o) ((o)->value.n)
#define tsvalue(o) ((TString*)(o)->value.gc)
#define ttisnil(o) (ttype(o) == LUA_TNIL)
#define ttisnumber(o) (ttype(o) == LUA_TNUMBER)
#define ttisstring(o) (ttype(o) == LUA_TSTRING)
#define luai_numisnan(a) (!((a) == (a)))
#define setsvalue(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TSTRING; }
#define luaO_nilobject (&luaO_nilobject_)

extern const TValue luaO_nilobject_;
extern const char ltableErr[];
void luaG_runerror(void*, const char*, ...);
TValue* newkey(void*, Table*, const TValue*);
const TValue* luaH_getstr(Table*, TString*);
const TValue* luaH_get(Table*, const TValue*);

#ifdef RANGE_LtableGetStr
#pragma dont_inline on
const TValue* luaH_getstr(Table* t, TString* key) {
    Node* n = hashstr(t, key);
    do {
        if (ttisstring(gkey(n)) && tsvalue(gkey(n)) == key)
            return gval(n);
        else
            n = gnext(n);
    } while (n);
    return luaO_nilobject;
}
#endif

#ifdef RANGE_LtableSet
#pragma dont_inline on
TValue* luaH_set(void* L, Table* t, const TValue* key) {
    const TValue* p = luaH_get(t, key);
    t->flags = 0;
    if (p != luaO_nilobject)
        return (TValue*)p;
    else {
        if (ttisnil(key)) luaG_runerror(L, ltableErr + 0x25);
        else if (ttisnumber(key) && luai_numisnan(nvalue(key)))
            luaG_runerror(L, ltableErr + 0x38);
        return newkey(L, t, key);
    }
}
#endif

#ifdef RANGE_LtableSetStr
#pragma dont_inline on
TValue* luaH_setstr(void* L, Table* t, TString* key) {
    const TValue* p = luaH_getstr(t, key);
    if (p != luaO_nilobject)
        return (TValue*)p;
    else {
        TValue k;
        setsvalue(L, &k, key);
        return newkey(L, t, &k);
    }
}
#endif

#define MAX_INT (0x7fffffff - 2)
const TValue* luaH_getnum(Table*, int);
int unbound_search(Table*, unsigned int);

#ifdef RANGE_LtableGetN
#pragma dont_inline on
int unbound_search(Table* t, unsigned int j) {
    unsigned int i = j;
    j++;
    while (!ttisnil(luaH_getnum(t, j))) {
        i = j;
        j *= 2;
        if (j > (unsigned int)MAX_INT) {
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

int luaH_getn(Table* t) {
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
#endif

#define LUA_TDEADKEY 11
#define gnode(t, i) (&(t)->node[i])
#define gcvalue(o) ((o)->value.gc)
#define iscollectable(o) (ttype(o) >= 4)
typedef TValue* StkId;
int arrayindex(const TValue*);
Node* mainposition(const Table*, const TValue*);
int luaO_rawequalObj(const TValue*, const TValue*);

#ifdef RANGE_LtableFindIndex
#pragma dont_inline on
int findindex(void* L, Table* t, StkId key) {
    int i;
    if (ttisnil(key)) return -1;
    i = arrayindex(key);
    if (0 < i && i <= t->sizearray)
        return i - 1;
    else {
        Node* n = mainposition(t, key);
        do {
            if (luaO_rawequalObj(gkey(n), key) ||
                (ttype(gkey(n)) == LUA_TDEADKEY && iscollectable(key) &&
                 gcvalue(gkey(n)) == gcvalue(key))) {
                i = (int)(n - gnode(t, 0));
                return i + t->sizearray;
            } else {
                n = gnext(n);
            }
        } while (n);
        luaG_runerror(L, ltableErr + 0);
        return 0;
    }
}
#endif
}
