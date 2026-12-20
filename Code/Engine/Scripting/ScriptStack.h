#pragma once
#include "Scripting/ScriptRegistry.h"

// Lua API calls made by the Wii script bridge.
extern "C" {
void lua_remove(ScriptState*, int);
const char* lua_typename(ScriptState*, int);
int lua_isuserdata(ScriptState*, int);
int lua_tointeger(ScriptState*, int);
ScriptFunction lua_tocfunction(ScriptState*, int);
ScriptState* lua_tothread(ScriptState*, int);
int lua_pushthread(ScriptState*);
int lua_gettop(ScriptState*);
void lua_settop(ScriptState*, int);
int luaL_error(ScriptState*, const char*, ...);
int lua_type(ScriptState*, int);
int lua_isnumber(ScriptState*, int);
int lua_isstring(ScriptState*, int);
int lua_iscfunction(ScriptState*, int);
double lua_tonumber(ScriptState*, int);
int lua_toboolean(ScriptState*, int);
const char* lua_tolstring(ScriptState*, int, unsigned*);
void* lua_touserdata(ScriptState*, int);
const void* lua_topointer(ScriptState*, int);
void lua_pushnil(ScriptState*);
void lua_pushboolean(ScriptState*, int);
void lua_pushnumber(ScriptState*, double);
void lua_pushstring(ScriptState*, const char*);
void lua_pushlightuserdata(ScriptState*, void*);
void lua_pushvalue(ScriptState*, int);
int lua_gc(ScriptState*, int, int);
}
