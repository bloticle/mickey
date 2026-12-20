typedef unsigned int size_t;
typedef struct lua_State lua_State;
typedef const char *(*lua_Reader)(lua_State *L, void *ud, size_t *sz);

#define NULL 0
#define EOF (-1)
#define LUAL_BUFFERSIZE 1024
#define LUA_ERRFILE 6

typedef struct FILE {
    char pad0[0x09];
    unsigned char eof;
    unsigned char error;
    char pad1[0x19];
    unsigned char *buffer_ptr;
    int buffer_len;
    char pad2[0x24];
} FILE;

typedef struct LoadF {
    int extraline;
    FILE *f;
    char buff[LUAL_BUFFERSIZE];
} LoadF;

extern char lauxStrings[];
extern FILE __files[];
#define stdin (&__files[0])
extern int errno;

extern int fwide(FILE *f, int mode);
extern int __fill_buffer(FILE *f);
extern int ungetc(int c, FILE *stream);
extern size_t fread(void *ptr, size_t size, size_t nmemb, FILE *stream);
extern FILE *fopen(const char *path, const char *mode);
extern FILE *freopen(const char *path, const char *mode, FILE *stream);
extern int fclose(FILE *stream);
extern char *strerror(int errnum);

#define getc(f) \
    ((fwide((f), -1) >= 0) ? EOF : \
     (((f)->buffer_len-- != 0) ? (int)(*(f)->buffer_ptr++) : __fill_buffer((f))))
#define feof(f) ((f)->eof)
#define ferror(f) ((f)->error)

extern int lua_gettop(lua_State *L);
extern void lua_settop(lua_State *L, int idx);
extern void lua_remove(lua_State *L, int idx);
extern const char *lua_tolstring(lua_State *L, int idx, size_t *len);
extern void lua_pushlstring(lua_State *L, const char *s, size_t len);
extern const char *lua_pushfstring(lua_State *L, const char *fmt, ...);
extern int lua_load(lua_State *L, lua_Reader reader, void *dt, const char *chunkname);

const char *getF(lua_State *L, void *ud, size_t *size) {
    LoadF *lf = (LoadF *)ud;
    (void)L;
    if (lf->extraline) {
        lf->extraline = 0;
        *size = 1;
        return lauxStrings + 0xDA;
    }
    if (feof(lf->f)) return NULL;
    *size = fread(lf->buff, 1, sizeof(lf->buff), lf->f);
    return (*size > 0) ? lf->buff : NULL;
}

static int errfile(lua_State *L, const char *what, int fnameindex) {
    const char *serr = strerror(errno);
    const char *filename = lua_tolstring(L, fnameindex, NULL) + 1;
    lua_pushfstring(L, lauxStrings + 0xDC, what, filename, serr);
    lua_remove(L, fnameindex);
    return LUA_ERRFILE;
}

int luaL_loadfile(lua_State *L, const char *filename) {
    LoadF lf;
    int status, readstatus;
    int c;
    int fnameindex = lua_gettop(L) + 1;
    lf.extraline = 0;
    if (filename == NULL) {
        lua_pushlstring(L, lauxStrings + 0xED, sizeof("=stdin") - 1);
        lf.f = stdin;
    } else {
        lua_pushfstring(L, lauxStrings + 0xF4, filename);
        lf.f = fopen(filename, lauxStrings + 0xF8);
        if (lf.f == NULL) return errfile(L, lauxStrings + 0xFA, fnameindex);
    }
    c = getc(lf.f);
    if (c == '#' || c == '@') {
        lf.extraline = 1;
        while ((c = getc(lf.f)) != EOF && c != '\n') ;
        if (c == '\n') c = getc(lf.f);
    }
    if (c == lauxStrings[0xFF] && filename) {
        lf.f = freopen(filename, lauxStrings + 0x104, lf.f);
        if (lf.f == NULL) return errfile(L, lauxStrings + 0x107, fnameindex);
        while ((c = getc(lf.f)) != EOF && c != lauxStrings[0xFF]) ;
        lf.extraline = 0;
    }
    ungetc(c, lf.f);
    status = lua_load(L, getF, &lf, lua_tolstring(L, -1, NULL));
    readstatus = ferror(lf.f);
    if (filename) fclose(lf.f);
    if (readstatus) {
        lua_settop(L, fnameindex);
        return errfile(L, lauxStrings + 0x10E, fnameindex);
    }
    lua_remove(L, fnameindex);
    return status;
}
