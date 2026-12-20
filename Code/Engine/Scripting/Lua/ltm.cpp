typedef unsigned char lu_byte;
#define CommonHeader GCObject* next; lu_byte tt; lu_byte marked
#define LUA_TTABLE 5
#define LUA_TUSERDATA 7
#define TM_N 17
#define NUM_TAGS 9

union GCObject;
struct TString;
struct Table {
    CommonHeader;
    lu_byte flags;
    lu_byte lsizenode;
    Table* metatable;
};
struct Udata {
    CommonHeader;
    Table* metatable;
};
struct TValue {
    union { GCObject* gc; void* p; double n; int b; } value;
    int tt;
};
struct global_State {
    char pad00[0x98];
    Table* mt[NUM_TAGS];
    TString* tmname[TM_N];
};
struct lua_State {
    CommonHeader;
    lu_byte status;
    TValue* top;
    TValue* base;
    global_State* l_G;
};

#define G(L) ((L)->l_G)
#define ttype(o) ((o)->tt)
#define hvalue(o) ((Table*)(o)->value.gc)
#define uvalue(o) ((Udata*)(o)->value.gc)
#define luaO_nilobject (&luaO_nilobject_)

extern "C" {
extern const TValue luaO_nilobject_;
const TValue* luaH_getstr(Table*, TString*);

#ifdef RANGE_LtmGet
#pragma dont_inline on
const TValue* luaT_gettm(Table* events, int event, TString* ename) {
    const TValue* tm = luaH_getstr(events, ename);
    if (ttype(tm) == 0) {
        events->flags |= (lu_byte)(1u << event);
        return 0;
    } else
        return tm;
}

const TValue* luaT_gettmbyobj(lua_State* L, const TValue* o, int event) {
    Table* mt;
    switch (ttype(o)) {
    case LUA_TTABLE:
        mt = hvalue(o)->metatable;
        break;
    case LUA_TUSERDATA:
        mt = uvalue(o)->metatable;
        break;
    default:
        mt = G(L)->mt[ttype(o)];
    }
    return (mt ? luaH_getstr(mt, G(L)->tmname[event]) : luaO_nilobject);
}
#endif
}
