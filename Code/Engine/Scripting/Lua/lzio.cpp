#include "Scripting/ScriptStack.h"

typedef unsigned int size_t;
typedef const char* (*lua_Reader)(ScriptState*, void*, size_t*);

struct ZIO {
    size_t n;
    const char* p;
    lua_Reader reader;
    void* data;
    ScriptState* L;
};

#define EOZ (-1)

extern "C" {
void* memcpy(void*, const void*, size_t);

#ifdef RANGE_Lzio
#pragma dont_inline on
int luaZ_fill(ZIO* z) {
    size_t size;
    ScriptState* L = z->L;
    const char* buff;
    buff = z->reader(L, z->data, &size);
    if (buff == 0 || size == 0) return EOZ;
    z->n = size - 1;
    z->p = buff;
    return (unsigned char)*z->p++;
}

int luaZ_lookahead(ZIO* z) {
    if (z->n == 0) {
        if (luaZ_fill(z) == EOZ)
            return EOZ;
        else {
            z->n++;
            z->p--;
        }
    }
    return (unsigned char)*z->p;
}

void luaZ_init(ScriptState* L, ZIO* z, lua_Reader reader, void* data) {
    z->L = L;
    z->reader = reader;
    z->data = data;
    z->n = 0;
    z->p = 0;
}

size_t luaZ_read(ZIO* z, void* b, size_t n) {
    while (n) {
        size_t m;
        if (luaZ_lookahead(z) == EOZ)
            return n;
        m = (n <= z->n) ? n : z->n;
        memcpy(b, z->p, m);
        z->n -= m;
        z->p += m;
        b = (char*)b + m;
        n -= m;
    }
    return 0;
}
#endif
}
