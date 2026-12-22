#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;
typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
} va_list[1];
#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(ap))
#define va_end(ap) ((void)0)

enum LuaType {
    NoValue = -1, Nil, Boolean, LightUserdata, Number, String,
    Table, Function, Userdata, Thread
};

struct GCObject {
    char header[5];
    unsigned char marked;
};

struct LuaString {
    char header[0x0C];
    size_t len;
};

struct LuaTable {
    char header[0x05];
    unsigned char marked;
    char pad[0x02];
    LuaTable* metatable;
};

struct LuaUdata {
    char header[0x08];
    LuaTable* metatable;
    LuaTable* env;
    size_t len;
};

struct Proto {
    char fields[0x1C];
    LuaString** upvalues;
    char fields2[4];
    int sizeupvalues;
};

struct UpVal {
    char fields[8];
    struct LuaValue* v;
};

struct Closure {
    char header[6];
    unsigned char native;
    unsigned char nupvalues;
    char fields[4];
    LuaTable* env;
    union {
        ScriptFunction function;
        Proto* p;
    } c;
};

struct LuaValue {
    union {
        double number;
        int boolean;
        void* pointer;
        GCObject* gc;
        LuaString* ts;
        LuaTable* h;
        LuaUdata* u;
        Closure* closure;
        ScriptState* thread;
    } value;
    int type;
};

struct ClosureWithUpvalues : Closure {
    LuaValue upvalue[1];
};

struct LClosureWithUpvals : Closure {
    UpVal* upvals[1];
};

struct LuaGlobals {
    char fields[0x40];
    unsigned int GCthreshold;
    unsigned int totalbytes;
    char fields1[0x58 - 0x48];
    ScriptFunction panic;
    char fields1b[0x60 - 0x5C];
    LuaValue registry;
    ScriptState* mainThread;
    char fields3[0x98 - 0x74];
    LuaTable* mt[9];
};

struct CallInfo {
    char header[4];
    LuaValue* func;
    LuaValue* top;
};

struct ScriptState {
    char header[6];
    unsigned char status;
    char pad7;
    LuaValue* top;
    LuaValue* base;
    LuaGlobals* globals;
    CallInfo* ci;
    char fields1[0x1C - 0x18];
    LuaValue* stack_last;
    LuaValue* stack;
    char fields1b[0x28 - 0x24];
    CallInfo* base_ci;
    char fields1c[0x34 - 0x2C];
    unsigned short nCcalls;
    char fields2[0x48 - 0x36];
    LuaValue env;
    LuaValue tmp;
};

struct ZIO {
    size_t n;
    const char* p;
    void* reader;
    void* data;
    ScriptState* L;
};

extern "C" {
LuaValue* index2adr(ScriptState*, int);
LuaValue* luaV_tonumber(const LuaValue*, LuaValue*);
int luaO_rawequalObj(const LuaValue*, const LuaValue*);
int luaV_lessthan(ScriptState*, const LuaValue*, const LuaValue*);
int luaV_tostring(ScriptState*, LuaValue*);
void luaC_step(ScriptState*);
int luaH_getn(LuaTable*);
LuaString* luaS_newlstr(ScriptState*, const char*, size_t);
const char* luaO_pushvfstring(ScriptState*, const char*, va_list);
LuaTable* getcurrenv(ScriptState*);
ClosureWithUpvalues* luaF_newCclosure(ScriptState*, int, LuaTable*);
void luaV_gettable(ScriptState*, const LuaValue*, LuaValue*, LuaValue*);
void luaV_settable(ScriptState*, const LuaValue*, LuaValue*, LuaValue*);
const LuaValue* luaH_get(LuaTable*, const LuaValue*);
const LuaValue* luaH_getnum(LuaTable*, int);
LuaTable* luaH_new(ScriptState*, int, int);
LuaValue* luaH_set(ScriptState*, LuaTable*, const LuaValue*);
LuaValue* luaH_setnum(ScriptState*, LuaTable*, int);
void luaC_barrierback(ScriptState*, LuaTable*);
void luaC_barrierf(ScriptState*, GCObject*, GCObject*);
void luaD_call(ScriptState*, LuaValue*, int);
typedef void (*Pfunc)(ScriptState*, void*);
int luaD_pcall(ScriptState*, Pfunc, void*, int, int);
void luaZ_init(ScriptState*, ZIO*, void*, void*);
int luaD_protectedparser(ScriptState*, ZIO*, const char*);
int luaU_dump(ScriptState*, const void*, void*, void*, int, signed char);
void luaG_errormsg(ScriptState*);
void luaG_runerror(ScriptState*, const char*, ...);
void luaD_growstack(ScriptState*, int);
ScriptState* luaE_newthread(ScriptState*);
void luaV_concat(ScriptState*, int, int);
void* luaS_newudata(ScriptState*, size_t, LuaTable*);
int luaH_next(ScriptState*, LuaTable*, LuaValue*);
void lua_pushnil(ScriptState*);
size_t strlen(const char*);
extern const LuaValue absent;
extern const char* typeNames[];
extern const double zeroNumber;
extern const char luaApiStrings[];

#define setobj2s(L, obj1, obj2) do { \
    const LuaValue* _o2 = (obj2); \
    LuaValue* _o1 = (obj1); \
    _o1->value = _o2->value; \
    _o1->type = _o2->type; \
} while (0)

#define luaC_checkGC(L) do { \
    if ((L)->globals->totalbytes >= (L)->globals->GCthreshold) \
        luaC_step(L); \
} while (0)

#define luaC_barriert(L, t, v) do { \
    if ((v)->type >= String && ((v)->value.gc->marked & 3) && ((t)->marked & 4)) \
        luaC_barrierback(L, t); \
} while (0)

#define luaC_objbarrier(L, p, o) do { \
    if (((o)->marked & 3) && ((p)->marked & 4)) \
        luaC_barrierf(L, (GCObject*)(p), (GCObject*)(o)); \
} while (0)

#define luaC_objbarriert(L, t, o) do { \
    if (((o)->marked & 3) && ((t)->marked & 4)) \
        luaC_barrierback(L, t); \
} while (0)

#define adjustresults(L, nres) do { \
    if ((nres) == -1 && (L)->top >= (L)->ci->top) \
        (L)->ci->top = (L)->top; \
} while (0)

#ifdef RANGE_LuaStack
int lua_gettop(ScriptState* state) {
    return state->top - state->base;
}

void lua_settop(ScriptState* state, int index) {
    if (index >= 0) {
        while (state->top < state->base + index) {
            state->top++->type = Nil;
        }
        state->top = state->base + index;
    } else {
        state->top += index + 1;
    }
}

void lua_remove(ScriptState* state, int index) {
    LuaValue* slot = index2adr(state, index);
    while (++slot < state->top) {
        slot[-1].value = slot->value;
        slot[-1].type = slot->type;
    }
    --state->top;
}
#endif

#ifdef RANGE_LuaTypes
void lua_pushvalue(ScriptState* state, int index) {
    LuaValue* source = index2adr(state, index);
    LuaValue* dest = state->top;
    dest->value = source->value;
    dest->type = source->type;
    ++state->top;
}

__declspec(noinline) int lua_type(ScriptState* state, int index) {
    LuaValue* slot = index2adr(state, index);
    return slot == &absent ? NoValue : slot->type;
}

const char* lua_typename(ScriptState*, int type) {
    return type == NoValue ? "no value" : typeNames[type];
}

int lua_iscfunction(ScriptState* state, int index) {
    LuaValue* slot = index2adr(state, index);
    return slot->type == Function && slot->value.closure->native;
}

int lua_isnumber(ScriptState* state, int index) {
    LuaValue converted;
    LuaValue* slot = index2adr(state, index);
    return slot->type == Number || luaV_tonumber(slot, &converted);
}

int lua_isstring(ScriptState* state, int index) {
    int type = lua_type(state, index);
    return type == String || type == Number;
}

int lua_isuserdata(ScriptState* state, int index) {
    int type = index2adr(state, index)->type;
    int match = 1;
    if (type != Userdata && type != LightUserdata)
        match = 0;
    return match;
}
#endif

#ifdef RANGE_LuaNumbers
double lua_tonumber(ScriptState* state, int index) {
    LuaValue converted;
    LuaValue* slot = index2adr(state, index);
    if (slot->type == Number || (slot = luaV_tonumber(slot, &converted)))
        return slot->value.number;
    return zeroNumber;
}

int lua_tointeger(ScriptState* state, int index) {
    LuaValue converted;
    LuaValue* slot = index2adr(state, index);
    if (slot->type == Number || (slot = luaV_tonumber(slot, &converted)))
        return (int)slot->value.number;
    return 0;
}

int lua_toboolean(ScriptState* state, int index) {
    LuaValue* slot = index2adr(state, index);
    return !(slot->type == Nil || (slot->type == Boolean && !slot->value.boolean));
}
#endif

#ifdef RANGE_LuaPointers
#pragma dont_inline on
ScriptFunction lua_tocfunction(ScriptState* state, int index) {
    LuaValue* slot = index2adr(state, index);
    int native = slot->type == Function && slot->value.closure->native;
    return !native ? 0 : slot->value.closure->c.function;
}

void* lua_touserdata(ScriptState* state, int index) {
    LuaValue* slot = index2adr(state, index);
    switch (slot->type) {
    case Userdata: return (char*)slot->value.pointer + 0x18;
    case LightUserdata: return slot->value.pointer;
    default: return 0;
    }
}

ScriptState* lua_tothread(ScriptState* state, int index) {
    LuaValue* slot = index2adr(state, index);
    return slot->type != Thread ? 0 : slot->value.thread;
}

const void* lua_topointer(ScriptState* state, int index) {
    LuaValue* slot = index2adr(state, index);
    switch (slot->type) {
    case Table: return slot->value.pointer;
    case Function: return slot->value.closure;
    case Thread: return slot->value.thread;
    case Userdata:
    case LightUserdata: return lua_touserdata(state, index);
    default: return 0;
    }
}

void lua_pushnil(ScriptState* state) {
    state->top->type = Nil;
    ++state->top;
}

void lua_pushnumber(ScriptState* state, double number) {
    LuaValue* slot = state->top;
    slot->value.number = number;
    slot->type = Number;
    ++state->top;
}
#endif

#ifdef RANGE_LuaPushInteger
void lua_pushinteger(ScriptState* state, int number) {
    LuaValue* slot = state->top;
    slot->value.number = number;
    slot->type = Number;
    ++state->top;
}
#endif

#ifdef RANGE_LuaPush
void lua_pushboolean(ScriptState* state, int value) {
    LuaValue* slot = state->top;
    slot->value.boolean = value != 0;
    slot->type = Boolean;
    ++state->top;
}

void lua_pushlightuserdata(ScriptState* state, void* pointer) {
    LuaValue* slot = state->top;
    slot->value.pointer = pointer;
    slot->type = LightUserdata;
    ++state->top;
}

int lua_pushthread(ScriptState* state) {
    LuaValue* slot = state->top;
    slot->value.thread = state;
    slot->type = Thread;
    ++state->top;
    return state->globals->mainThread == state;
}
#endif

#ifdef RANGE_LuaCompare
int lua_rawequal(ScriptState* L, int index1, int index2) {
    LuaValue* o1 = index2adr(L, index1);
    LuaValue* o2 = index2adr(L, index2);
    return (o1 == &absent || o2 == &absent) ? 0 : luaO_rawequalObj(o1, o2);
}

int lua_lessthan(ScriptState* L, int index1, int index2) {
    LuaValue* o1 = index2adr(L, index1);
    LuaValue* o2 = index2adr(L, index2);
    return (o1 == &absent || o2 == &absent) ? 0 : luaV_lessthan(L, o1, o2);
}
#endif

#ifdef RANGE_LuaStrings
const char* lua_tolstring(ScriptState* L, int idx, size_t* len) {
    LuaValue* o = index2adr(L, idx);
    if (o->type != String) {
        if (!luaV_tostring(L, o)) {
            if (len != 0) *len = 0;
            return 0;
        }
        luaC_checkGC(L);
        o = index2adr(L, idx);
    }
    if (len != 0) *len = o->value.ts->len;
    return (const char*)(o->value.ts + 1);
}

size_t lua_objlen(ScriptState* L, int idx) {
    LuaValue* o = index2adr(L, idx);
    switch (o->type) {
    case String: return o->value.ts->len;
    case Userdata: return o->value.u->len;
    case Table: return luaH_getn(o->value.h);
    case Number:
        return luaV_tostring(L, o) ? o->value.ts->len : 0;
    default: return 0;
    }
}
#endif

#ifdef RANGE_LuaPushStrings
__declspec(noinline) void lua_pushlstring(ScriptState* L, const char* s, size_t len) {
    luaC_checkGC(L);
    LuaValue* slot = L->top;
    slot->value.ts = luaS_newlstr(L, s, len);
    slot->type = String;
    ++L->top;
}

void lua_pushstring(ScriptState* L, const char* s) {
    if (s == 0)
        lua_pushnil(L);
    else
        lua_pushlstring(L, s, strlen(s));
}

const char* lua_pushvfstring(ScriptState* L, const char* fmt, va_list argp) {
    luaC_checkGC(L);
    return luaO_pushvfstring(L, fmt, argp);
}

const char* lua_pushfstring(ScriptState* L, const char* fmt, ...) {
    const char* ret;
    va_list argp;
    luaC_checkGC(L);
    va_start(argp, fmt);
    ret = luaO_pushvfstring(L, fmt, argp);
    va_end(argp);
    return ret;
}

void lua_pushcclosure(ScriptState* L, ScriptFunction fn, int n) {
    ClosureWithUpvalues* cl;
    luaC_checkGC(L);
    cl = luaF_newCclosure(L, n, getcurrenv(L));
    cl->c.function = fn;
    L->top -= n;
    while (n--) {
        setobj2s(L, &cl->upvalue[n], L->top + n);
    }
    LuaValue* slot = L->top;
    slot->value.closure = cl;
    slot->type = Function;
    ++L->top;
}
#endif

#ifdef RANGE_LuaGet
void lua_gettable(ScriptState* L, int idx) {
    LuaValue* t = index2adr(L, idx);
    luaV_gettable(L, t, L->top - 1, L->top - 1);
}

void lua_getfield(ScriptState* L, int idx, const char* k) {
    LuaValue* t = index2adr(L, idx);
    LuaValue key;
    key.value.ts = luaS_newlstr(L, k, strlen(k));
    key.type = String;
    luaV_gettable(L, t, &key, L->top);
    ++L->top;
}

void lua_rawget(ScriptState* L, int idx) {
    LuaValue* t = index2adr(L, idx);
    setobj2s(L, L->top - 1, luaH_get(t->value.h, L->top - 1));
}

void lua_rawgeti(ScriptState* L, int idx, int n) {
    LuaValue* t = index2adr(L, idx);
    setobj2s(L, L->top, luaH_getnum(t->value.h, n));
    ++L->top;
}

void lua_createtable(ScriptState* L, int narray, int nrec) {
    luaC_checkGC(L);
    LuaValue* slot = L->top;
    slot->value.h = luaH_new(L, narray, nrec);
    slot->type = Table;
    ++L->top;
}

int lua_getmetatable(ScriptState* L, int objindex) {
    LuaValue* obj = index2adr(L, objindex);
    LuaTable* mt = 0;
    int res;
    switch (obj->type) {
    case Table:
        mt = obj->value.h->metatable;
        break;
    case Userdata:
        mt = obj->value.u->metatable;
        break;
    default:
        mt = L->globals->mt[obj->type];
        break;
    }
    if (mt == 0) {
        res = 0;
    } else {
        LuaValue* slot = L->top;
        slot->value.h = mt;
        slot->type = Table;
        ++L->top;
        res = 1;
    }
    return res;
}
#endif

#ifdef RANGE_LuaSet
void lua_getfenv(ScriptState* L, int idx) {
    LuaValue* o = index2adr(L, idx);
    switch (o->type) {
    case Function: {
        LuaValue* slot = L->top;
        slot->value.h = o->value.closure->env;
        slot->type = Table;
        break;
    }
    case Userdata: {
        LuaValue* slot = L->top;
        slot->value.h = o->value.u->env;
        slot->type = Table;
        break;
    }
    case Thread:
        setobj2s(L, L->top, &o->value.thread->env);
        break;
    default:
        L->top->type = Nil;
        break;
    }
    ++L->top;
}

void lua_settable(ScriptState* L, int idx) {
    LuaValue* t = index2adr(L, idx);
    luaV_settable(L, t, L->top - 2, L->top - 1);
    L->top -= 2;
}

void lua_setfield(ScriptState* L, int idx, const char* k) {
    LuaValue* t = index2adr(L, idx);
    LuaValue key;
    key.value.ts = luaS_newlstr(L, k, strlen(k));
    key.type = String;
    luaV_settable(L, t, &key, L->top - 1);
    --L->top;
}

void lua_rawset(ScriptState* L, int idx) {
    LuaValue* t = index2adr(L, idx);
    setobj2s(L, luaH_set(L, t->value.h, L->top - 2), L->top - 1);
    luaC_barriert(L, t->value.h, L->top - 1);
    L->top -= 2;
}

void lua_rawseti(ScriptState* L, int idx, int n) {
    LuaValue* o = index2adr(L, idx);
    setobj2s(L, luaH_setnum(L, o->value.h, n), L->top - 1);
    luaC_barriert(L, o->value.h, L->top - 1);
    --L->top;
}
#endif

#ifdef RANGE_LuaCall
int lua_setmetatable(ScriptState* L, int objindex) {
    LuaValue* obj = index2adr(L, objindex);
    LuaTable* mt;
    if ((L->top - 1)->type == Nil)
        mt = 0;
    else
        mt = (L->top - 1)->value.h;
    switch (obj->type) {
    case Table:
        obj->value.h->metatable = mt;
        if (mt) {
            luaC_objbarriert(L, obj->value.h, mt);
        }
        break;
    case Userdata:
        obj->value.u->metatable = mt;
        if (mt) {
            luaC_objbarrier(L, (GCObject*)obj->value.u, mt);
        }
        break;
    default:
        L->globals->mt[obj->type] = mt;
        break;
    }
    --L->top;
    return 1;
}

int lua_setfenv(ScriptState* L, int idx) {
    int res = 1;
    LuaValue* o = index2adr(L, idx);
    switch (o->type) {
    case Function:
        o->value.closure->env = (L->top - 1)->value.h;
        break;
    case Userdata:
        o->value.u->env = (L->top - 1)->value.h;
        break;
    case Thread: {
        LuaValue* env = &o->value.thread->env;
        env->value.h = (L->top - 1)->value.h;
        env->type = Table;
        break;
    }
    default:
        res = 0;
        break;
    }
    if (res) {
        luaC_objbarrier(L, o->value.gc, (L->top - 1)->value.gc);
    }
    --L->top;
    return res;
}

void lua_call(ScriptState* L, int nargs, int nresults) {
    LuaValue* func = L->top - (nargs + 1);
    luaD_call(L, func, nresults);
    adjustresults(L, nresults);
}

struct CallS {
    LuaValue* func;
    int nresults;
};

static void f_call(ScriptState* L, void* ud) {
    CallS* c = (CallS*)ud;
    luaD_call(L, c->func, c->nresults);
}

int lua_pcall(ScriptState* L, int nargs, int nresults, int errfunc) {
    CallS c;
    int status;
    int func;
    if (errfunc == 0)
        func = 0;
    else {
        LuaValue* o = index2adr(L, errfunc);
        func = (char*)o - (char*)L->stack;
    }
    c.func = L->top - (nargs + 1);
    c.nresults = nresults;
    status = luaD_pcall(L, f_call, &c, (char*)c.func - (char*)L->stack, func);
    adjustresults(L, nresults);
    return status;
}
#endif

#ifdef RANGE_LuaLoad
int lua_load(ScriptState* L, void* reader, void* data, const char* chunkname) {
    ZIO z;
    int status;
    if (!chunkname) chunkname = luaApiStrings + 0x20;
    luaZ_init(L, &z, reader, data);
    status = luaD_protectedparser(L, &z, chunkname);
    return status;
}

int lua_dump(ScriptState* L, void* writer, void* data, int a4, signed char strip) {
    int status;
    LuaValue* o = L->top - 1;
    if (o->type == Function && !o->value.closure->native)
        status = luaU_dump(L, o->value.closure->c.function, writer, data, a4, strip);
    else
        status = 1;
    return status;
}

int lua_status(ScriptState* L) {
    return L->status;
}
#endif

#ifdef RANGE_LuaNext
int lua_error(ScriptState* L) {
    luaG_errormsg(L);
    return 0;
}

int lua_next(ScriptState* L, int idx) {
    LuaValue* t = index2adr(L, idx);
    int more = luaH_next(L, t->value.h, L->top - 1);
    if (more)
        ++L->top;
    else
        --L->top;
    return more;
}
#endif

#ifdef RANGE_LuaStart
LuaValue* index2adr(ScriptState* L, int idx) {
    if (idx > 0) {
        LuaValue* o = L->base + (idx - 1);
        if (o >= L->top) return const_cast<LuaValue*>(&absent);
        return o;
    } else if (idx > -10000) {
        return L->top + idx;
    } else switch (idx) {
    case -10000: return &L->globals->registry;
    case -10001: {
        Closure* func = L->ci->func->value.closure;
        LuaValue* slot = &L->tmp;
        slot->value.h = func->env;
        slot->type = Table;
        return slot;
    }
    case -10002: return &L->env;
    default: {
        Closure* func = L->ci->func->value.closure;
        idx = -10002 - idx;
        return (idx <= func->nupvalues)
            ? &((ClosureWithUpvalues*)func)->upvalue[idx - 1]
            : const_cast<LuaValue*>(&absent);
    }
    }
}

LuaTable* getcurrenv(ScriptState* L) {
    if (L->ci == L->base_ci)
        return L->env.value.h;
    else
        return L->ci->func->value.closure->env;
}

void luaA_pushobject(ScriptState* L, const LuaValue* o) {
    setobj2s(L, L->top, o);
    ++L->top;
}

int lua_checkstack(ScriptState* L, int size) {
    int res = 1;
    if (size > 8000 || (L->top - L->base + size) > 8000)
        res = 0;
    else if (size > 0) {
        if ((char*)L->stack_last - (char*)L->top <= size * (int)sizeof(LuaValue))
            luaD_growstack(L, size);
        if (L->ci->top < L->top + size)
            L->ci->top = L->top + size;
    }
    return res;
}

void lua_xmove(ScriptState* from, ScriptState* to, int n) {
    int i;
    if (from == to) return;
    from->top -= n;
    for (i = 0; i < n; i++) {
        setobj2s(to, to->top++, from->top + i);
    }
}

void lua_setlevel(ScriptState* from, ScriptState* to) {
    to->nCcalls = from->nCcalls;
}

ScriptFunction lua_atpanic(ScriptState* L, ScriptFunction panicf) {
    ScriptFunction old = L->globals->panic;
    L->globals->panic = panicf;
    return old;
}

ScriptState* lua_newthread(ScriptState* L) {
    luaC_checkGC(L);
    ScriptState* L1 = luaE_newthread(L);
    LuaValue* slot = L->top;
    slot->value.thread = L1;
    slot->type = Thread;
    ++L->top;
    return L1;
}
#endif

#ifdef RANGE_LuaStackEdit
void lua_insert(ScriptState* L, int idx) {
    LuaValue* p = index2adr(L, idx);
    LuaValue* q;
    for (q = L->top; q > p; q--) {
        setobj2s(L, q, q - 1);
    }
    setobj2s(L, p, L->top);
}

void lua_replace(ScriptState* L, int idx) {
    LuaValue* o;
    if (idx == -10001 && L->ci == L->base_ci)
        luaG_runerror(L, luaApiStrings);
    o = index2adr(L, idx);
    if (idx == -10001) {
        Closure* func = L->ci->func->value.closure;
        func->env = (L->top - 1)->value.h;
        if ((L->top - 1)->type >= String) {
            luaC_objbarrier(L, (GCObject*)func, (L->top - 1)->value.gc);
        }
    } else {
        setobj2s(L, o, L->top - 1);
        if (idx < -10002 && (L->top - 1)->type >= String) {
            luaC_objbarrier(L, L->ci->func->value.gc, (L->top - 1)->value.gc);
        }
    }
    --L->top;
}
#endif

#ifdef RANGE_LuaTail
void lua_concat(ScriptState* L, int n) {
    if (n >= 2) {
        luaC_checkGC(L);
        luaV_concat(L, n, (int)(L->top - L->base) - 1);
        L->top -= (n - 1);
    } else if (n == 0) {
        LuaValue* slot = L->top;
        slot->value.ts = luaS_newlstr(L, luaApiStrings + 0x22, 0);
        slot->type = String;
        ++L->top;
    }
}

void* lua_newuserdata(ScriptState* L, size_t size) {
    void* u;
    luaC_checkGC(L);
    u = luaS_newudata(L, size, getcurrenv(L));
    LuaValue* slot = L->top;
    slot->value.pointer = u;
    slot->type = Userdata;
    ++L->top;
    return (char*)u + 0x18;
}

static const char* aux_upvalue(LuaValue* fi, int n, LuaValue** val) {
    Closure* f;
    if (fi->type != Function) return 0;
    f = fi->value.closure;
    if (f->native) {
        if (!(1 <= n && n <= f->nupvalues)) return 0;
        *val = &((ClosureWithUpvalues*)f)->upvalue[n - 1];
        return luaApiStrings + 0x22;
    } else {
        Proto* p = f->c.p;
        if (!(1 <= n && n <= p->sizeupvalues)) return 0;
        *val = ((LClosureWithUpvals*)f)->upvals[n - 1]->v;
        return (const char*)(p->upvalues[n - 1] + 1);
    }
}

const char* lua_getupvalue(ScriptState* L, int funcindex, int n) {
    const char* name;
    LuaValue* val;
    name = aux_upvalue(index2adr(L, funcindex), n, &val);
    if (name) {
        setobj2s(L, L->top, val);
        ++L->top;
    }
    return name;
}

const char* lua_setupvalue(ScriptState* L, int funcindex, int n) {
    const char* name;
    LuaValue* val;
    LuaValue* fi = index2adr(L, funcindex);
    name = aux_upvalue(fi, n, &val);
    if (name) {
        --L->top;
        setobj2s(L, val, L->top);
        if (L->top->type >= String) {
            luaC_objbarrier(L, fi->value.gc, L->top->value.gc);
        }
    }
    return name;
}
#endif
}
