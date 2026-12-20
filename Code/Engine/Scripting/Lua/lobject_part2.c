typedef unsigned long size_t;
typedef struct __va_list_struct {
  char gpr;
  char fpr;
  char reserved[2];
  char *input_arg_area;
  char *reg_save_area;
} va_list[1];

extern void *__va_arg(va_list ap, int kind);
#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(ap))
#define va_end(ap) ((void)0)
#define va_arg(ap, type) (*(type *)__va_arg(ap, _var_arg_typeof(type)))

#define NULL ((void *)0)
#define LUA_TNUMBER 3
#define LUA_TSTRING 4

union GCObject;
struct TValue {
  union { union GCObject *gc; void *p; double n; int b; } value;
  int tt;
};
struct lua_State {
  char pad00[0x08];
  struct TValue *top;
  struct TValue *base;
  void *l_G;
  void *ci;
  const unsigned int *savedpc;
  struct TValue *stack_last;
};

#define setnvalue(obj, x) { struct TValue *i_o = (obj); i_o->value.n = (x); i_o->tt = LUA_TNUMBER; }
#define setsvalue2s(L, obj, x) { struct TValue *i_o = (obj); i_o->value.gc = (union GCObject *)(x); i_o->tt = LUA_TSTRING; }
#define svalue(o) ((const char *)(o)->value.gc + 0x10)
#define incr_top(L) { if ((char *)(L)->stack_last - (char *)(L)->top <= (int)sizeof(struct TValue)) fn_1_3FF730(L, 1); (L)->top++; }

extern void fn_1_4083B8(struct lua_State *L, const char *str); /* pushstr */
extern union GCObject *fn_1_40CD2C(struct lua_State *L, const char *str, size_t l); /* luaS_newlstr */
extern void fn_1_3FF730(struct lua_State *L, int n); /* luaD_growstack */
extern void fn_1_414878(struct lua_State *L, int total, int last); /* luaV_concat */

extern char *strchr(const char *s, int c);
extern int sprintf(char *s, const char *format, ...);
extern char *strncpy(char *dst, const char *src, size_t n);
extern size_t strlen(const char *s);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern size_t strcspn(const char *s1, const char *s2);
extern char *strncat(char *dst, const char *src, size_t n);

#define pushstr fn_1_4083B8
#define luaS_newlstr fn_1_40CD2C
#define luaV_concat fn_1_414878

const char *luaO_pushvfstring(struct lua_State *L, const char *fmt, va_list argp) {
  int n = 1;
  pushstr(L, "");
  for (;;) {
    const char *e = strchr(fmt, '%');
    if (e == NULL) break;
    setsvalue2s(L, L->top, luaS_newlstr(L, fmt, (size_t)(e - fmt)));
    incr_top(L);
    switch (*(e + 1)) {
      case 's': {
        const char *s = va_arg(argp, char *);
        if (s == NULL) s = "(null)";
        pushstr(L, s);
        break;
      }
      case 'c': {
        char buff[2];
        buff[0] = (char)va_arg(argp, int);
        buff[1] = '\0';
        pushstr(L, buff);
        break;
      }
      case 'd': {
        setnvalue(L->top, (double)va_arg(argp, int));
        incr_top(L);
        break;
      }
      case 'f': {
        setnvalue(L->top, (double)va_arg(argp, double));
        incr_top(L);
        break;
      }
      case 'p': {
        char buff[4 * sizeof(void *) + 8];
        sprintf(buff, "%p", va_arg(argp, void *));
        pushstr(L, buff);
        break;
      }
      case '%': {
        pushstr(L, "%");
        break;
      }
      default: {
        char buff[3];
        buff[0] = '%';
        buff[1] = *(e + 1);
        buff[2] = '\0';
        pushstr(L, buff);
        break;
      }
    }
    n += 2;
    fmt = e + 2;
  }
  pushstr(L, fmt);
  luaV_concat(L, n + 1, (int)(L->top - L->base) - 1);
  L->top -= n;
  return svalue(L->top - 1);
}

const char *luaO_pushfstring(struct lua_State *L, const char *fmt, ...) {
  const char *msg;
  va_list argp;
  va_start(argp, fmt);
  msg = luaO_pushvfstring(L, fmt, argp);
  va_end(argp);
  return msg;
}

#define RETS "..."
#define PRE  "[string \""
#define POS  "\"]"
#define addstr(a,b,l) (memcpy(a,b,(l)*sizeof(char)), a += (l))

void luaO_chunkid(char *out, const char *source, size_t bufflen) {
  if (*source == '=') {
    strncpy(out, source + 1, bufflen);
    out[bufflen - 1] = '\0';
  }
  else {
    if (*source == '@') {
      size_t l;
      source++;
      bufflen -= sizeof(" '...' ");
      l = strlen(source);
      strcpy(out, "");
      if (l > bufflen) {
        source += (l - bufflen);
        strcat(out, "...");
      }
      strcat(out, source);
    }
    else {
      size_t len = strcspn(source, "\n\r");
      bufflen -= sizeof(" [string \"...\"] ");
      if (len > bufflen) len = bufflen;
      strcpy(out, "[string \"");
      if (source[len] != '\0') {
        strncat(out, source, len);
        strcat(out, "...");
      }
      else
        strcat(out, source);
      strcat(out, "\"]");
    }
  }
}
