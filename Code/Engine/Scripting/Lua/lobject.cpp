typedef unsigned int size_t;
#define LUA_TNIL 0
#define LUA_TBOOLEAN 1
#define LUA_TLIGHTUSERDATA 2
#define LUA_TNUMBER 3
#define LUA_TSTRING 4

union GCObject;
struct TValue {
    union { GCObject* gc; void* p; double n; int b; } value;
    int tt;
};
struct lua_State {
    char pad00[0x08];
    TValue* top;
    TValue* base;
    void* l_G;
    void* ci;
    const unsigned int* savedpc;
    TValue* stack_last;
};

#define ttype(o) ((o)->tt)
#define nvalue(o) ((o)->value.n)
#define bvalue(o) ((o)->value.b)
#define pvalue(o) ((o)->value.p)
#define gcvalue(o) ((o)->value.gc)
#define setsvalue2s(L, obj, x) { TValue* i_o = (obj); i_o->value.gc = (GCObject*)(x); i_o->tt = LUA_TSTRING; }
#define incr_top(L) { if ((char*)(L)->stack_last - (char*)(L)->top <= (int)sizeof(TValue)) luaD_growstack(L, 1); (L)->top++; }

extern "C" {
GCObject* luaS_newlstr(lua_State*, const char*, size_t);
size_t strlen(const char*);
void luaD_growstack(lua_State*, int);

#ifdef RANGE_LobjectEq
#pragma dont_inline on
int luaO_rawequalObj(const TValue* t1, const TValue* t2) {
    if (ttype(t1) != ttype(t2)) return 0;
    else switch (ttype(t1)) {
    case LUA_TNIL:
        return 1;
    case LUA_TNUMBER:
        return nvalue(t1) == nvalue(t2);
    case LUA_TBOOLEAN:
        return bvalue(t1) == bvalue(t2);
    case LUA_TLIGHTUSERDATA:
        return pvalue(t1) == pvalue(t2);
    default:
        return gcvalue(t1) == gcvalue(t2);
    }
}
#endif

#ifdef RANGE_LobjectPushstr
#pragma dont_inline on
void pushstr(lua_State* L, const char* str) {
    setsvalue2s(L, L->top, luaS_newlstr(L, str, strlen(str)));
    incr_top(L);
}
#endif
}
