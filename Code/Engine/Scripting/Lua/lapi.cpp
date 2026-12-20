#include "Scripting/ScriptStack.h"

enum LuaType {
    NoValue = -1, Nil, Boolean, LightUserdata, Number, String,
    Table, Function, Userdata, Thread
};

struct Closure {
    char header[6];
    unsigned char native;
    char fields[9];
    ScriptFunction function;
};

struct LuaValue {
    union {
        double number;
        int boolean;
        void* pointer;
        Closure* closure;
        ScriptState* thread;
    } value;
    int type;
};

struct LuaGlobals {
    char fields[0x70];
    ScriptState* mainThread;
};

struct ScriptState {
    char header[8];
    LuaValue* top;
    LuaValue* base;
    LuaGlobals* globals;
};

extern "C" {
LuaValue* index2adr(ScriptState*, int);
LuaValue* luaV_tonumber(const LuaValue*, LuaValue*);
extern const LuaValue absent;
extern const char* typeNames[];
extern const char typeStrings[];
extern const double zeroNumber;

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
    return type == NoValue ? typeStrings + 0x17 : typeNames[type];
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
    return !native ? 0 : slot->value.closure->function;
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
}
