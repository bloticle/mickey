#include "Scripting/ScriptArgs.h"
#include "Scripting/ScriptStack.h"

extern "C" {
extern const double numericZero;
struct EntityDirectory;
extern EntityDirectory* directory;
void LookupSymbol(ScriptArgs*, const char*);
Handle FindNamedHandle(EntityDirectory*, const Name&);
void AssignText(void*, const char*);

#ifdef RANGE_MessageText
bool MessageFailed(FormatBuffer* message) { return message->failed; }

__declspec(noinline) const char* GetMessage(FormatBuffer* message) {
    if (!message->full) {
        char* read = message->begin;
        char* write = read;
        while (read != message->end) {
            if (read[0] == '%' && read[1] == '%') ++read;
            *write++ = *read++;
        }
        *write = 0;
        message->full = true;
    }
    return message->begin;
}

void AppendMessage(FormatBuffer* message, FormatBuffer* other) {
    AppendString(message, GetMessage(other));
}
#endif

#ifdef RANGE_MessageName
void AppendItemName(FormatBuffer* message, const Name& name) {
    const char* text = name.text;
    if (message->full) return;
    AppendString(message, text);
}
#endif

#pragma dont_inline on
#ifdef RANGE_ScriptStack
int Count(ScriptArgs* args) {
    return lua_gettop(args->state);
}

void ScriptError(ScriptArgs* args, const char* message) {
    luaL_error(args->state, message);
}

void PushValue(ScriptArgs* args, int index) {
    lua_pushvalue(args->state, index);
}

void PushNil(ScriptArgs* args) {
    lua_pushnil(args->state);
}

void WriteBool(ScriptArgs* args, bool value) {
    lua_pushboolean(args->state, value);
}

void PushBool(ScriptArgs* args, bool value) {
    WriteBool(args, value);
}
#endif

#ifdef RANGE_ScriptValues
void WriteFloat(ScriptArgs* args, float value) {
    lua_pushnumber(args->state, value);
}

void PushFloat(ScriptArgs* args, float value) {
    WriteFloat(args, value);
}

void WriteString(ScriptArgs* args, const char* value) {
    lua_pushstring(args->state, value);
}

void PushString(ScriptArgs* args, const char* value) {
    WriteString(args, value);
}

void PushPointer(ScriptArgs* args, void* value) {
    lua_pushlightuserdata(args->state, value);
}
#endif

#ifdef RANGE_ScriptConversions
void WriteHandle(ScriptArgs* args, const Handle& value) {
    if (!value.id)
        lua_pushnil(args->state);
    else
        lua_pushlightuserdata(args->state, (void*)value.id);
}

void PushHandle(ScriptArgs* args, const Handle& value) {
    WriteHandle(args, value);
}

void Drop(ScriptArgs* args, int count) {
    lua_settop(args->state, -count - 1);
}

bool ReadBool(ScriptArgs* args) {
    bool value;
    if (lua_isnumber(args->state, -1)) {
        value = numericZero != lua_tonumber(args->state, -1);
    } else if (lua_isstring(args->state, -1)) {
        const char* text = lua_tolstring(args->state, -1, 0);
        if (!CompareNames(text, "true"))
            value = true;
        else if (!CompareNames(text, "false"))
            value = false;
        else
            value = lua_toboolean(args->state, -1) != 0;
    } else {
        value = lua_toboolean(args->state, -1) != 0;
    }
    lua_settop(args->state, -2);
    return value;
}

void PopBool(ScriptArgs* args, bool& value) {
    value = ReadBool(args);
}

int ReadInt(ScriptArgs* args) {
    if (lua_isnumber(args->state, -1)) {
        int value = (int)lua_tonumber(args->state, -1);
        lua_settop(args->state, -2);
        return value;
    }
    if (lua_type(args->state, -1) == 1) {
        int value = lua_toboolean(args->state, -1);
        lua_settop(args->state, -2);
        return value;
    }
    if (lua_isstring(args->state, -1)) {
        LookupSymbol(args, lua_tolstring(args->state, -1, 0));
        if (lua_isnumber(args->state, -1)) {
            int value = (int)lua_tonumber(args->state, -1);
            lua_settop(args->state, -3);
            return value;
        }
        lua_tolstring(args->state, -10004, 0);
        lua_settop(args->state, -2);
        return 0;
    }
    lua_tolstring(args->state, -10004, 0);
    lua_settop(args->state, -2);
    return 0;
}

void PopInt(ScriptArgs* args, int& value) {
    value = ReadInt(args);
}

float ReadFloat(ScriptArgs* args) {
    float value = lua_tonumber(args->state, -1);
    lua_settop(args->state, -2);
    return value;
}

void PopFloat(ScriptArgs* args, float& value) {
    value = ReadFloat(args);
}

#pragma dont_inline off
void ReadName(Name* out, ScriptArgs* args) {
    if (lua_type(args->state, -1) == 0) {
        lua_tolstring(args->state, -10004, 0);
        out->text = Intern(0);
        return;
    }
    Name name = {Intern(lua_tolstring(args->state, -1, 0))};
    lua_settop(args->state, -2);
    RetainName(&name);
    out->text = name.text;
    ReleaseName(&name);
}

#pragma dont_inline on
void PopName(ScriptArgs* args, Name& value) {
    Name name;
    ReadName(&name, args);
    const char* text = name.text;
    if (value.text != text) {
        Name copy = {text};
        RetainName(&copy);
        ReleaseName(&value);
        value.text = copy.text;
    }
    ReleaseName(&name);
}

void PopText(ScriptArgs* args, void* out) {
    AssignText(out, lua_tolstring(args->state, -1, 0));
    lua_settop(args->state, -2);
}

#pragma dont_inline on
const void* ReadPointer(ScriptArgs* args) {
    const void* value = lua_topointer(args->state, -1);
    lua_settop(args->state, -2);
    return value;
}

void PopPointer(ScriptArgs* args, const void*& value) {
    value = ReadPointer(args);
}
#else
void ReadName(Name*, ScriptArgs*);
#endif

#ifdef RANGE_ScriptEntities
#pragma dont_inline off
__declspec(noinline) void ReadHandle(Handle& out, ScriptArgs* args) {
    if (lua_isstring(args->state, -1)) {
        Name name;
        ReadName(&name, args);
        out.id = FindNamedHandle(directory, name).id;
        ReleaseName(&name);
        return;
    }
    unsigned raw = (unsigned)lua_topointer(args->state, -1);
    lua_settop(args->state, -2);
    out.id = raw;
}

#pragma dont_inline off
void PopHandle(ScriptArgs* args, Handle& value) {
    Handle handle(Handle::ForWrite);
    ReadHandle(handle, args);
    value.id = handle.id;
}

__declspec(noinline) EntityView* ReadEntity(ScriptArgs* args) {
    Handle handle(Handle::ForWrite);
    ReadHandle(handle, args);
    World* registry = world;
    return handle.id == 0 ? 0 : Resolve(registry, handle);
}

void PopEntityPointer(ScriptArgs* args, EntityView*& entity) {
    entity = ReadEntity(args);
}

bool IsNativeFunction(ScriptArgs* args, int index) {
    return lua_iscfunction(args->state, index) > 0;
}

bool IsFunction(ScriptArgs* args, int index) {
    return lua_type(args->state, index) == 6;
}

bool IsLightUserdata(ScriptArgs* args, int index) {
    return lua_type(args->state, index) == 2;
}

bool IsNumber(ScriptArgs* args, int index) {
    return lua_isnumber(args->state, index) == 1;
}

void StepCollector(ScriptArgs* args) {
    lua_gc(args->state, 5, 1);
}

void Collect(ScriptArgs* args) {
    lua_gc(args->state, 2, 1);
}
#endif
}
