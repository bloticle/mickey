#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;

struct FILE {
    unsigned char _pad0[0x0A];
    unsigned char eof;
    unsigned char _padB[0x24 - 0x0B];
    unsigned char* buffer_ptr;
    int buffer_len;
    unsigned char _pad2C[0x50 - 0x2C];
};

struct luaL_Reg {
    const char* name;
    int (*func)(ScriptState* L);
};

#define LUAL_BUFFERSIZE 1024
struct luaL_Buffer {
    char* p;
    int lvl;
    ScriptState* L;
    char buffer[LUAL_BUFFERSIZE];
};

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX  (-10001)
#define LUA_GLOBALSINDEX  (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

#define LUA_TNUMBER 3
#define LUA_FILEHANDLE (liolibStrings + 0x17)

#define IO_INPUT  1
#define IO_OUTPUT 2

#define EOF (-1)

#define stdin  (&__files[0])
#define stdout (&__files[1])
#define stderr (&__files[2])

#define lua_pop(L, n) lua_settop(L, -(n)-1)
#define lua_tostring(L, i) lua_tolstring(L, (i), 0)
#define luaL_argcheck(L, cond, numarg, extramsg) \
    ((void)((cond) || luaL_argerror(L, (numarg), (extramsg))))
#define luaL_checkstring(L, n) luaL_checklstring(L, (n), 0)
#define luaL_optstring(L, n, d) luaL_optlstring(L, (n), (d), 0)

#define feof(f) ((f)->eof)
#define getc(f) (fwide((f), -1) >= 0 ? EOF : ((f)->buffer_len-- ? *(f)->buffer_ptr++ : __load_buffer(f)))

extern "C" {

extern int errno;
extern FILE __files[];
extern const char liolibStrings[];
extern const char* const fnames[];
extern const int seek_modes[];
extern const char* const seek_modenames[];
extern const int buf_modes[];
extern const char* const buf_modenames[];
extern const luaL_Reg iolib[];
extern const luaL_Reg flib[];

int lua_gettop(ScriptState*);
void lua_settop(ScriptState*, int);
void lua_replace(ScriptState*, int);
void lua_pushvalue(ScriptState*, int);
int lua_type(ScriptState*, int);
int lua_rawequal(ScriptState*, int, int);
double lua_tonumber(ScriptState*, int);
int lua_tointeger(ScriptState*, int);
int lua_toboolean(ScriptState*, int);
const char* lua_tolstring(ScriptState*, int, size_t*);
size_t lua_objlen(ScriptState*, int);
int (*lua_tocfunction(ScriptState*, int))(ScriptState*);
void* lua_touserdata(ScriptState*, int);
void lua_pushnil(ScriptState*);
void lua_pushnumber(ScriptState*, double);
void lua_pushinteger(ScriptState*, int);
void lua_pushlstring(ScriptState*, const char*, size_t);
void lua_pushstring(ScriptState*, const char*);
const char* lua_pushfstring(ScriptState*, const char*, ...);
void lua_pushcclosure(ScriptState*, int (*)(ScriptState*), int);
void lua_pushboolean(ScriptState*, int);
void lua_getfield(ScriptState*, int, const char*);
void lua_rawgeti(ScriptState*, int, int);
void lua_createtable(ScriptState*, int, int);
int lua_getmetatable(ScriptState*, int);
void lua_getfenv(ScriptState*, int);
void lua_setfield(ScriptState*, int, const char*);
void lua_rawseti(ScriptState*, int, int);
int lua_setmetatable(ScriptState*, int);
int lua_setfenv(ScriptState*, int);
void* lua_newuserdata(ScriptState*, size_t);

int luaL_argerror(ScriptState*, int, const char*);
int luaL_error(ScriptState*, const char*, ...);
int luaL_checkoption(ScriptState*, int, const char*, const char* const*);
int luaL_newmetatable(ScriptState*, const char*);
void* luaL_checkudata(ScriptState*, int, const char*);
void luaL_checkstack(ScriptState*, int, const char*);
void luaL_checkany(ScriptState*, int);
const char* luaL_checklstring(ScriptState*, int, size_t*);
const char* luaL_optlstring(ScriptState*, int, const char*, size_t*);
int luaL_optinteger(ScriptState*, int, int);
void luaL_register(ScriptState*, const char*, const luaL_Reg*);
char* luaL_prepbuffer(luaL_Buffer*);
void luaL_pushresult(luaL_Buffer*);
void luaL_buffinit(ScriptState*, luaL_Buffer*);

size_t strlen(const char*);
int setvbuf(FILE*, char*, int, size_t);
int __load_buffer(FILE*);
char* fgets(char*, int, FILE*);
int ungetc(int, FILE*);
size_t fread(void*, size_t, size_t, FILE*);
size_t fwrite(const void*, size_t, size_t, FILE*);
int fclose(FILE*);
int fflush(FILE*);
FILE* fopen(const char*, const char*);
long ftell(FILE*);
int fseek(FILE*, long, int);
void clearerr(FILE*);
int fprintf(FILE*, const char*, ...);
int fscanf(FILE*, const char*, ...);
char* strerror(int);
int fwide(FILE*, int);

int io_noclose(ScriptState* L);
int io_pclose(ScriptState* L);
int io_fclose(ScriptState* L);
int io_readline(ScriptState* L);

#pragma dont_inline on

int pushresult(ScriptState* L, int i, const char* filename) {
    int en = errno;
    if (i) {
        lua_pushboolean(L, 1);
        return 1;
    } else {
        lua_pushnil(L);
        if (filename)
            lua_pushfstring(L, liolibStrings + 0x0D, filename, strerror(en));
        else
            lua_pushfstring(L, liolibStrings + 0x14, strerror(en));
        lua_pushinteger(L, en);
        return 3;
    }
}

void fileerror(ScriptState* L, int arg, const char* filename) {
    lua_pushfstring(L, liolibStrings + 0x0D, filename, strerror(errno));
    luaL_argerror(L, arg, lua_tostring(L, -1));
}

#define topfile(L) ((FILE**)luaL_checkudata((L), 1, LUA_FILEHANDLE))

int io_type(ScriptState* L) {
    void* ud;
    luaL_checkany(L, 1);
    ud = lua_touserdata(L, 1);
    lua_getfield(L, LUA_REGISTRYINDEX, LUA_FILEHANDLE);
    if (ud == 0 || !lua_getmetatable(L, 1) || !lua_rawequal(L, -2, -1))
        lua_pushnil(L);
    else if (*((FILE**)ud) == 0)
        lua_pushlstring(L, liolibStrings + 0x1D, 11);
    else
        lua_pushlstring(L, liolibStrings + 0x29, 4);
    return 1;
}

FILE* tofile(ScriptState* L) {
    FILE** f = topfile(L);
    if (*f == 0)
        luaL_error(L, liolibStrings + 0x2E);
    return *f;
}

FILE** newfile(ScriptState* L) {
    FILE** pf = (FILE**)lua_newuserdata(L, sizeof(FILE*));
    *pf = 0;
    lua_getfield(L, LUA_REGISTRYINDEX, LUA_FILEHANDLE);
    lua_setmetatable(L, -2);
    return pf;
}

int io_noclose(ScriptState* L) {
    lua_pushnil(L);
    lua_pushlstring(L, liolibStrings + 0x4B, 26);
    return 2;
}

int io_pclose(ScriptState* L) {
    FILE** p = topfile(L);
    *p = 0;
    return pushresult(L, 0, 0);
}

int io_fclose(ScriptState* L) {
    FILE** p = topfile(L);
    int ok = (fclose(*p) == 0);
    *p = 0;
    return pushresult(L, ok, 0);
}

int aux_close(ScriptState* L) {
    lua_getfenv(L, 1);
    lua_getfield(L, -1, liolibStrings + 0x66);
    return lua_tocfunction(L, -1)(L);
}

int io_close(ScriptState* L) {
    if (lua_type(L, 1) == -1)
        lua_rawgeti(L, LUA_ENVIRONINDEX, IO_OUTPUT);
    tofile(L);
    return aux_close(L);
}

int io_gc(ScriptState* L) {
    FILE* f = *topfile(L);
    if (f != 0)
        aux_close(L);
    return 0;
}

int io_tostring(ScriptState* L) {
    FILE* f = *topfile(L);
    if (f == 0)
        lua_pushlstring(L, liolibStrings + 0x6E, 13);
    else
        lua_pushfstring(L, liolibStrings + 0x7C, f);
    return 1;
}

int io_open(ScriptState* L) {
    const char* filename = luaL_checkstring(L, 1);
    const char* mode = luaL_optstring(L, 2, liolibStrings + 0x86);
    FILE** pf = newfile(L);
    *pf = fopen(filename, mode);
    return (*pf == 0) ? pushresult(L, 0, filename) : 1;
}

int io_popen(ScriptState* L) {
    const char* filename = luaL_checkstring(L, 1);
    const char* mode = luaL_optstring(L, 2, liolibStrings + 0x86);
    FILE** pf = newfile(L);
    luaL_error(L, liolibStrings + 0x88);
    *pf = 0;
    return pushresult(L, 0, filename);
}

int io_tmpfile(ScriptState* L) {
    (void)L;
    return 0;
}

FILE* getiofile(ScriptState* L, int findex) {
    FILE* f;
    lua_rawgeti(L, LUA_ENVIRONINDEX, findex);
    f = *(FILE**)lua_touserdata(L, -1);
    if (f == 0)
        luaL_error(L, liolibStrings + 0x9E, fnames[findex - 1]);
    return f;
}

int g_iofile(ScriptState* L, int f, const char* mode) {
    if (lua_type(L, 1) > 0) {
        const char* filename = lua_tostring(L, 1);
        if (filename) {
            FILE** pf = newfile(L);
            *pf = fopen(filename, mode);
            if (*pf == 0)
                fileerror(L, 1, filename);
        } else {
            tofile(L);
            lua_pushvalue(L, 1);
        }
        lua_rawseti(L, LUA_ENVIRONINDEX, f);
    }
    lua_rawgeti(L, LUA_ENVIRONINDEX, f);
    return 1;
}

int io_input(ScriptState* L) {
    return g_iofile(L, IO_INPUT, liolibStrings + 0x86);
}

int io_output(ScriptState* L) {
    return g_iofile(L, IO_OUTPUT, liolibStrings + 0xB9);
}

void aux_lines(ScriptState* L, int idx, int toclose) {
    lua_pushvalue(L, idx);
    lua_pushboolean(L, toclose);
    lua_pushcclosure(L, io_readline, 2);
}

int f_lines(ScriptState* L) {
    tofile(L);
    aux_lines(L, 1, 0);
    return 1;
}

int io_lines(ScriptState* L) {
    if (lua_type(L, 1) <= 0) {
        lua_rawgeti(L, LUA_ENVIRONINDEX, IO_INPUT);
        return f_lines(L);
    } else {
        const char* filename = luaL_checkstring(L, 1);
        FILE** pf = newfile(L);
        *pf = fopen(filename, liolibStrings + 0x86);
        if (*pf == 0)
            fileerror(L, 1, filename);
        aux_lines(L, lua_gettop(L), 1);
        return 1;
    }
}

int read_number(ScriptState* L, FILE* f) {
    double d;
    if (fscanf(f, liolibStrings + 0xBB, &d) == 1) {
        lua_pushnumber(L, d);
        return 1;
    } else {
        return 0;
    }
}

int test_eof(ScriptState* L, FILE* f) {
    int c = getc(f);
    ungetc(c, f);
    lua_pushlstring(L, 0, 0);
    return (c != EOF);
}

int read_line(ScriptState* L, FILE* f) {
    luaL_Buffer b;
    luaL_buffinit(L, &b);
    for (;;) {
        size_t l;
        char* p = luaL_prepbuffer(&b);
        if (fgets(p, LUAL_BUFFERSIZE, f) == 0) {
            luaL_pushresult(&b);
            return (lua_objlen(L, -1) > 0);
        }
        l = strlen(p);
        if (l == 0 || p[l - 1] != '\n') {
            b.p += l;
        } else {
            b.p += (l - 1);
            luaL_pushresult(&b);
            return 1;
        }
    }
}

int read_chars(ScriptState* L, FILE* f, size_t n) {
    size_t rlen;
    size_t nr;
    luaL_Buffer b;
    luaL_buffinit(L, &b);
    rlen = LUAL_BUFFERSIZE;
    do {
        char* p = luaL_prepbuffer(&b);
        if (rlen > n) rlen = n;
        nr = fread(p, sizeof(char), rlen, f);
        b.p += nr;
        n -= nr;
    } while (n > 0 && nr == rlen);
    luaL_pushresult(&b);
    return (n == 0 || lua_objlen(L, -1) > 0);
}

int g_read(ScriptState* L, FILE* f, int first) {
    int nargs = lua_gettop(L) - 1;
    int success;
    int n;
    clearerr(f);
    if (nargs == 0) {
        success = read_line(L, f);
        n = first + 1;
    } else {
        luaL_checkstack(L, nargs + 20, liolibStrings + 0xBF);
        success = 1;
        for (n = first; nargs-- && success; n++) {
            if (lua_type(L, n) == LUA_TNUMBER) {
                size_t l = (size_t)lua_tointeger(L, n);
                success = (l == 0) ? test_eof(L, f) : read_chars(L, f, l);
            } else {
                const char* p = lua_tostring(L, n);
                luaL_argcheck(L, p && p[0] == '*', n, liolibStrings + 0xD2);
                switch (p[1]) {
                case 'n':
                    success = read_number(L, f);
                    break;
                case 'l':
                    success = read_line(L, f);
                    break;
                case 'a':
                    read_chars(L, f, ~((size_t)0));
                    success = 1;
                    break;
                default:
                    return luaL_argerror(L, n, liolibStrings + 0xE1);
                }
            }
        }
    }
    if (feof(f))
        return pushresult(L, 0, 0);
    if (!success) {
        lua_pop(L, 1);
        lua_pushnil(L);
    }
    return n - first;
}

int io_read(ScriptState* L) {
    return g_read(L, getiofile(L, IO_INPUT), 1);
}

int io_readall(ScriptState* L) {
    const char* filename = luaL_checkstring(L, 1);
    FILE* f = fopen(filename, liolibStrings + 0xF0);
    if (f == 0)
        return 0;
    read_chars(L, f, ~((size_t)0));
    fclose(f);
    if (feof(f))
        return pushresult(L, 0, 0);
    return 1;
}

int f_read(ScriptState* L) {
    return g_read(L, tofile(L), 2);
}

int io_readline(ScriptState* L) {
    FILE* f = *(FILE**)lua_touserdata(L, lua_upvalueindex(1));
    int sucess;
    if (f == 0)
        luaL_error(L, liolibStrings + 0xF3);
    sucess = read_line(L, f);
    if (feof(f))
        return luaL_error(L, liolibStrings + 0x14, strerror(errno));
    if (sucess)
        return 1;
    else {
        if (lua_toboolean(L, lua_upvalueindex(2))) {
            lua_settop(L, 0);
            lua_pushvalue(L, lua_upvalueindex(1));
            aux_close(L);
        }
        return 0;
    }
}

int g_write(ScriptState* L, FILE* f, int arg) {
    int nargs = lua_gettop(L) - 1;
    int status = 1;
    for (; nargs--; arg++) {
        if (lua_type(L, arg) == LUA_TNUMBER) {
            status = status && fprintf(f, liolibStrings + 0x10A, lua_tonumber(L, arg)) > 0;
        } else {
            size_t l;
            const char* s = luaL_checklstring(L, arg, &l);
            status = status && (fwrite(s, sizeof(char), l, f) == l);
        }
    }
    return pushresult(L, status, 0);
}

int io_write(ScriptState* L) {
    return g_write(L, getiofile(L, IO_OUTPUT), 1);
}

int io_writeall(ScriptState* L) {
    const char* filename = luaL_checkstring(L, 1);
    FILE* f = fopen(filename, liolibStrings + 0x110);
    int status;
    size_t l;
    const char* s;
    if (f == 0)
        return 0;
    s = luaL_checklstring(L, 2, &l);
    status = (fwrite(s, sizeof(char), l, f) == l);
    fclose(f);
    return pushresult(L, status, 0);
}

int f_write(ScriptState* L) {
    return g_write(L, tofile(L), 2);
}

int f_seek(ScriptState* L) {
    FILE* f = tofile(L);
    int op = luaL_checkoption(L, 2, liolibStrings + 0x117, seek_modenames);
    long offset = luaL_optinteger(L, 3, 0);
    op = fseek(f, offset, seek_modes[op]);
    if (op)
        return pushresult(L, 0, 0);
    else {
        lua_pushinteger(L, ftell(f));
        return 1;
    }
}

int f_setvbuf(ScriptState* L) {
    FILE* f = tofile(L);
    int op = luaL_checkoption(L, 2, 0, buf_modenames);
    size_t sz = luaL_optinteger(L, 3, LUAL_BUFFERSIZE);
    int res = setvbuf(f, 0, buf_modes[op], sz);
    return pushresult(L, res == 0, 0);
}

int io_flush(ScriptState* L) {
    return pushresult(L, fflush(getiofile(L, IO_OUTPUT)) == 0, 0);
}

int f_flush(ScriptState* L) {
    return pushresult(L, fflush(tofile(L)) == 0, 0);
}

void createmeta(ScriptState* L) {
    luaL_newmetatable(L, LUA_FILEHANDLE);
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, liolibStrings + 0x18F);
    luaL_register(L, 0, flib);
}

void createstdfile(ScriptState* L, FILE* f, int k, const char* fname) {
    *newfile(L) = f;
    if (k > 0) {
        lua_pushvalue(L, -1);
        lua_rawseti(L, LUA_ENVIRONINDEX, k);
    }
    lua_pushvalue(L, -2);
    lua_setfenv(L, -2);
    lua_setfield(L, -3, fname);
}

void newfenv(ScriptState* L, int (*cls)(ScriptState*)) {
    lua_createtable(L, 0, 1);
    lua_pushcclosure(L, cls, 0);
    lua_setfield(L, -2, liolibStrings + 0x66);
}

int luaopen_io(ScriptState* L) {
    createmeta(L);
    newfenv(L, io_fclose);
    lua_replace(L, LUA_ENVIRONINDEX);
    luaL_register(L, liolibStrings + 0x197, iolib);
    newfenv(L, io_noclose);
    createstdfile(L, stdin, IO_INPUT, liolibStrings + 0x19A);
    createstdfile(L, stdout, IO_OUTPUT, liolibStrings + 0x1A0);
    createstdfile(L, stderr, 0, liolibStrings + 0x1A7);
    lua_pop(L, 1);
    lua_getfield(L, -1, liolibStrings + 0x143);
    newfenv(L, io_pclose);
    lua_setfenv(L, -2);
    lua_pop(L, 1);
    return 1;
}

}
