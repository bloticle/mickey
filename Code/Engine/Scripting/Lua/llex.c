typedef unsigned long size_t;
#define NULL 0

typedef unsigned char lu_byte;
typedef double lua_Number;

#define MAX_INT (2147483647 - 2)
#define MAX_SIZET ((size_t)(~(size_t)0) - 2)
#define EOZ (-1)
#define LUA_ERRSYNTAX 3
#define LUA_IDSIZE 60
#define LUA_MINBUFFER 32

#define FIRST_RESERVED 257

enum RESERVED {
  TK_AND = FIRST_RESERVED, TK_BREAK, TK_CONTINUE,
  TK_DO, TK_ELSE, TK_ELSEIF, TK_END, TK_FALSE, TK_FOR, TK_FUNCTION,
  TK_IF, TK_IN, TK_LOCAL, TK_NIL, TK_NOT, TK_OR, TK_REPEAT,
  TK_RETURN, TK_THEN, TK_TRUE, TK_UNTIL, TK_WHILE,
  /* other terminal symbols */
  TK_CONCAT, TK_DOTS, TK_EQ, TK_GE, TK_LE, TK_NE, TK_NUMBER,
  TK_NAME, TK_STRING, TK_SHL, TK_SHR, TK_XOR, TK_EOS
};

#define NUM_RESERVED (TK_WHILE - FIRST_RESERVED + 1)

#define CommonHeader struct GCObject *next; lu_byte tt; lu_byte marked

typedef struct GCObject {
  CommonHeader;
} GCObject;

typedef union TString {
  double u_d;
  struct {
    CommonHeader;
    lu_byte reserved;
    unsigned int hash;
    size_t len;
  } tsv;
} TString;

typedef union Value {
  GCObject *gc;
  void *p;
  lua_Number n;
  int b;
} Value;

typedef struct lua_TValue {
  Value value;
  int tt;
} TValue;

typedef struct Table Table;

typedef struct Mbuffer {
  char *buffer;
  size_t n;
  size_t buffsize;
} Mbuffer;

typedef struct Zio {
  size_t n;
  const char *p;
} ZIO;

typedef union {
  lua_Number r;
  TString *ts;
} SemInfo;

typedef struct Token {
  int token;
  SemInfo seminfo;
} Token;

typedef struct FuncState {
  void *f;
  Table *h;
} FuncState;

typedef struct lua_State lua_State;

typedef struct LexState {
  int current;
  int linenumber;
  int lastline;
  Token t;
  Token lookahead;
  FuncState *fs;
  lua_State *L;
  ZIO *z;
  Mbuffer *buff;
  TString *source;
  char decpoint;
} LexState;

struct __locale_cmap {
  char pad[0x08];
  const unsigned short *ctype_map;
  char pad2[0x04];
  const unsigned char *lower_map;
};

struct __locale {
  char pad[0x38];
  struct __locale_cmap *cmap;
};

extern struct __locale _current_locale;

#define __msl_isctype(c, mask) (((int)(c) < 0 || (int)(c) >= 0x100) ? 0 : (_current_locale.cmap->ctype_map[(int)(c)] & (mask)))
static __inline int __msl_isalpha(int c) { return __msl_isctype(c, 0x0001); }
static __inline int __msl_iscntrl(int c) { return __msl_isctype(c, 0x0004); }
static __inline int __msl_isdigit(int c) { return __msl_isctype(c, 0x0008); }
static __inline int __msl_isspace(int c) { return __msl_isctype(c, 0x0100); }
static __inline int __msl_isalnum(int c) { return __msl_isctype(c, 0x0009); }
static __inline int __msl_tolower(int c) {
  return (c < 0 || c >= 0x100) ? c : _current_locale.cmap->lower_map[c];
}
#define isalpha(c)  __msl_isalpha(c)
#define iscntrl(c)  __msl_iscntrl(c)
#define isdigit(c)  __msl_isdigit(c)
#define isspace(c)  __msl_isspace(c)
#define isalnum(c)  __msl_isalnum(c)
#define tolower(c)  __msl_tolower(c)

struct lconv {
  char *decimal_point;
};

extern size_t strlen(const char *s);
extern char *strchr(const char *s, int c);
extern struct lconv *localeconv(void);

extern TString *luaS_newlstr(lua_State *L, const char *str, size_t l);
extern TValue *luaH_setstr(lua_State *L, Table *t, TString *key);
extern int luaZ_fill(ZIO *z);
extern void luaZ_resizebuffer(lua_State *L, Mbuffer *buff, size_t size);
extern const char *luaO_pushfstring(lua_State *L, const char *fmt, ...);
extern void luaO_chunkid(char *out, const char *source, size_t bufflen);
extern int luaO_str2d(const char *s, lua_Number *result);
extern void luaD_throw(lua_State *L, int errcode);

#define zgetc(z) (((z)->n--) > 0 ? (unsigned char)(*(z)->p++) : luaZ_fill(z))
#define next(ls) (ls->current = zgetc(ls->z))
#define currIsNewline(ls) (ls->current == '\n' || ls->current == '\r')
#define getstr(ts) ((const char *)((ts) + 1))

#define luaZ_sizebuffer(buff) ((buff)->buffsize)
#define luaZ_bufflen(buff) ((buff)->n)
#define luaZ_buffer(buff) ((buff)->buffer)
#define luaZ_resetbuffer(buff) ((buff)->n = 0)

#define luaS_fix(s) ((s)->tsv.marked |= (1 << 5))
#define setbvalue(obj, x) { TValue *i_o = (obj); i_o->value.b = (x); i_o->tt = 1; }

#define MAXSRC 80

/* ORDER RESERVED */
const char *const luaX_tokens[] = {
  "and", "break", "continue", "do", "else", "elseif",
  "end", "false", "for", "function", "if",
  "in", "local", "nil", "not", "or", "repeat",
  "return", "then", "true", "until", "while",
  "..", "...", "==", ">=", "<=", "~=",
  "<number>", "<name>", "<string>", "<<", ">>", "^^", "<eof>",
  NULL
};

#define save_and_next(ls) (save(ls, ls->current), next(ls))

void luaX_lexerror(LexState *ls, const char *msg, int token);

static void save(LexState *ls, int c) {
  Mbuffer *b = ls->buff;
  if (b->n + 1 > b->buffsize) {
    size_t newsize;
    if (b->buffsize >= MAX_SIZET / 2)
      luaX_lexerror(ls, "lexical element too long", 0);
    newsize = b->buffsize * 2;
    luaZ_resizebuffer(ls->L, b, newsize);
  }
  b->buffer[b->n++] = (char)c;
}

void luaX_init(lua_State *L) {
  const char *s;
  int i;
  for (i = 0; i < NUM_RESERVED; i++) {
    s = luaX_tokens[i];
    {
      TString *ts = luaS_newlstr(L, s, strlen(s));
      luaS_fix(ts);
      ts->tsv.reserved = (lu_byte)(i + 1);
    }
  }
}

const char *luaX_token2str(LexState *ls, int token) {
  if (token < FIRST_RESERVED) {
    if (iscntrl(token))
      return luaO_pushfstring(ls->L, "char(%d)", token);
    else
      return luaO_pushfstring(ls->L, "%c", token);
  }
  else
    return luaX_tokens[token - FIRST_RESERVED];
}

static const char *txtToken(LexState *ls, int token) {
  switch (token) {
    case TK_NAME:
    case TK_STRING:
    case TK_NUMBER:
      save(ls, '\0');
      return luaZ_buffer(ls->buff);
    default:
      return luaX_token2str(ls, token);
  }
}

void luaX_lexerror(LexState *ls, const char *msg, int token) {
  char buff[MAXSRC];
  luaO_chunkid(buff, getstr(ls->source), MAXSRC);
  msg = luaO_pushfstring(ls->L, "%s:%d: %s", buff, ls->linenumber, msg);
  if (token)
    luaO_pushfstring(ls->L, "%s near '%s'", msg, txtToken(ls, token));
  luaD_throw(ls->L, LUA_ERRSYNTAX);
}

void luaX_syntaxerror(LexState *ls, const char *msg) {
  luaX_lexerror(ls, msg, ls->t.token);
}

TString *luaX_newstring(LexState *ls, const char *str, size_t l) {
  lua_State *L = ls->L;
  TString *ts = luaS_newlstr(L, str, l);
  TValue *o = luaH_setstr(L, ls->fs->h, ts);
  if (o->tt == 0)
    setbvalue(o, 1);
  return ts;
}

static void inclinenumber(LexState *ls) {
  int old = ls->current;
  next(ls);
  if (currIsNewline(ls) && ls->current != old)
    next(ls);
  if (++ls->linenumber >= MAX_INT)
    luaX_syntaxerror(ls, "chunk has too many lines");
}

void luaX_setinput(lua_State *L, LexState *ls, ZIO *z, TString *source) {
  ls->decpoint = '.';
  ls->L = L;
  ls->lookahead.token = TK_EOS;
  ls->z = z;
  ls->fs = NULL;
  ls->linenumber = 1;
  ls->lastline = 1;
  ls->source = source;
  luaZ_resizebuffer(ls->L, ls->buff, LUA_MINBUFFER);
  next(ls);
}

static int check_next(LexState *ls, const char *set) {
  int c = ls->current;
  if (!strchr(set, c))
    return 0;
  save(ls, c);
  next(ls);
  return 1;
}

static void buffreplace(LexState *ls, char from, char to) {
  size_t n = luaZ_bufflen(ls->buff);
  char *p = luaZ_buffer(ls->buff);
  while (n--)
    if (p[n] == from) p[n] = to;
}

static void trydecpoint(LexState *ls, SemInfo *seminfo) {
  struct lconv *cv = localeconv();
  char old = ls->decpoint;
  ls->decpoint = (cv ? cv->decimal_point[0] : '.');
  buffreplace(ls, old, ls->decpoint);
  if (!luaO_str2d(luaZ_buffer(ls->buff), &seminfo->r)) {
    buffreplace(ls, ls->decpoint, '.');
    luaX_lexerror(ls, "malformed number", TK_NUMBER);
  }
}

static void read_numeral(LexState *ls, SemInfo *seminfo) {
  if (ls->current == '0') {
    save_and_next(ls);
    if (ls->current == 'x') {
      int val = 0;
      int i = 0;
      int c;
      next(ls);
      do {
        c = tolower(ls->current);
        if (isdigit(c))
          val = (val << 4) + (c - '0');
        else if (c >= 'a' && c <= 'f')
          val = (val << 4) + (c - 'a' + 10);
        next(ls);
        c = tolower(ls->current);
      } while (++i < 8 && (isdigit(c) || (c >= 'a' && c <= 'f')));
      seminfo->r = (lua_Number)val;
      return;
    }
  }
  while (isdigit(ls->current) || ls->current == '.')
    save_and_next(ls);
  if (check_next(ls, "Ee"))
    check_next(ls, "+-");
  while (isalnum(ls->current) || ls->current == '_')
    save_and_next(ls);
  save(ls, '\0');
  buffreplace(ls, '.', ls->decpoint);
  if (!luaO_str2d(luaZ_buffer(ls->buff), &seminfo->r))
    trydecpoint(ls, seminfo);
}

static int skip_sep(LexState *ls) {
  int count = 0;
  int s = ls->current;
  save_and_next(ls);
  while (ls->current == '=') {
    save_and_next(ls);
    count++;
  }
  return (ls->current == s) ? count : (-count) - 1;
}

static void read_long_string(LexState *ls, SemInfo *seminfo, int sep) {
  int cont = 0;
  (void)(cont);
  save_and_next(ls);
  if (currIsNewline(ls))
    inclinenumber(ls);
  for (;;) {
    switch (ls->current) {
      case EOZ:
        luaX_lexerror(ls, (seminfo) ? "unfinished long string" :
                                      "unfinished long comment", TK_EOS);
        break;
      case '[': {
        if (skip_sep(ls) == sep) {
          save_and_next(ls);
          cont++;
          if (sep == 0)
            luaX_lexerror(ls, "nesting of [[...]] is deprecated", '[');
        }
        break;
      }
      case ']': {
        if (skip_sep(ls) == sep) {
          save_and_next(ls);
          goto endloop;
        }
        break;
      }
      case '\n':
      case '\r': {
        save(ls, '\n');
        inclinenumber(ls);
        if (!seminfo) luaZ_resetbuffer(ls->buff);
        break;
      }
      default: {
        if (seminfo) save_and_next(ls);
        else next(ls);
      }
    }
  } endloop:
  if (seminfo)
    seminfo->ts = luaX_newstring(ls, luaZ_buffer(ls->buff) + (2 + sep),
                                     luaZ_bufflen(ls->buff) - 2 * (2 + sep));
}

static void read_string(LexState *ls, int del, SemInfo *seminfo) {
  save_and_next(ls);
  while (ls->current != del) {
    switch (ls->current) {
      case EOZ:
        luaX_lexerror(ls, "unfinished string", TK_EOS);
        continue;
      case '\n':
      case '\r':
        luaX_lexerror(ls, "unfinished string", TK_STRING);
        continue;
      case '\\': {
        int c;
        next(ls);
        switch (ls->current) {
          case 'a': c = '\a'; break;
          case 'b': c = '\b'; break;
          case 'f': c = '\f'; break;
          case 'n': c = '\n'; break;
          case 'r': c = '\r'; break;
          case 't': c = '\t'; break;
          case 'v': c = '\v'; break;
          case '\n':
          case '\r': save(ls, '\n'); inclinenumber(ls); continue;
          case EOZ: continue;
          case 'x': {
            int i = 0;
            int ch;
            c = 0;
            next(ls);
            do {
              ch = tolower(ls->current);
              if (isdigit(ch))
                c = (c << 4) + (ch - '0');
              else if (ch >= 'a' && ch <= 'f')
                c = (c << 4) + (ch - 'a' + 10);
              next(ls);
              ch = tolower(ls->current);
            } while (++i < 2 && (isdigit(ch) || (ch >= 'a' && ch <= 'f')));
            save(ls, c);
            continue;
          }
          default: {
            if (!isdigit(ls->current))
              save_and_next(ls);
            else {
              int i = 0;
              c = 0;
              do {
                c = 10 * c + (ls->current - '0');
                next(ls);
              } while (++i < 3 && isdigit(ls->current));
              if (c > 255)
                luaX_lexerror(ls, "escape sequence too large", TK_STRING);
              save(ls, c);
            }
            continue;
          }
        }
        save(ls, c);
        next(ls);
        continue;
      }
      default:
        save_and_next(ls);
    }
  }
  save_and_next(ls);
  seminfo->ts = luaX_newstring(ls, luaZ_buffer(ls->buff) + 1,
                                   luaZ_bufflen(ls->buff) - 2);
}

static int llex(LexState *ls, SemInfo *seminfo) {
  luaZ_resetbuffer(ls->buff);
  for (;;) {
    switch (ls->current) {
      case '\n':
      case '\r': {
        inclinenumber(ls);
        continue;
      }
      case '-': {
        next(ls);
        if (ls->current != '-') return '-';
        next(ls);
        if (ls->current == '[') {
          int sep = skip_sep(ls);
          luaZ_resetbuffer(ls->buff);
          if (sep >= 0) {
            read_long_string(ls, NULL, sep);
            luaZ_resetbuffer(ls->buff);
            continue;
          }
        }
        while (!currIsNewline(ls) && ls->current != EOZ)
          next(ls);
        continue;
      }
      case '[': {
        int sep = skip_sep(ls);
        if (sep >= 0) {
          read_long_string(ls, seminfo, sep);
          return TK_STRING;
        }
        else if (sep == -1) return '[';
        else luaX_lexerror(ls, "invalid long string delimiter", TK_STRING);
      }
      case '=': {
        next(ls);
        if (ls->current != '=') return '=';
        else { next(ls); return TK_EQ; }
      }
      case '<': {
        next(ls);
        if (ls->current == '<') { next(ls); return TK_SHL; }
        if (ls->current != '=') return '<';
        else { next(ls); return TK_LE; }
      }
      case '>': {
        next(ls);
        if (ls->current == '>') { next(ls); return TK_SHR; }
        if (ls->current != '=') return '>';
        else { next(ls); return TK_GE; }
      }
      case '~': {
        next(ls);
        if (ls->current != '=') return '~';
        else { next(ls); return TK_NE; }
      }
      case '^': {
        next(ls);
        if (ls->current != '^') return '^';
        else { next(ls); return TK_XOR; }
      }
      case '"':
      case '\'': {
        read_string(ls, ls->current, seminfo);
        return TK_STRING;
      }
      case '.': {
        save_and_next(ls);
        if (check_next(ls, ".")) {
          if (check_next(ls, "."))
            return TK_DOTS;
          else return TK_CONCAT;
        }
        else if (!isdigit(ls->current)) return '.';
        else {
          read_numeral(ls, seminfo);
          return TK_NUMBER;
        }
      }
      case EOZ: {
        return TK_EOS;
      }
      default: {
        if (isspace(ls->current)) {
          next(ls);
          continue;
        }
        else if (isdigit(ls->current)) {
          read_numeral(ls, seminfo);
          return TK_NUMBER;
        }
        else if (isalpha(ls->current) || ls->current == '_') {
          TString *ts;
          do {
            save_and_next(ls);
          } while (isalnum(ls->current) || ls->current == '_');
          ts = luaX_newstring(ls, luaZ_buffer(ls->buff),
                                  luaZ_bufflen(ls->buff));
          if (ts->tsv.reserved > 0)
            return ts->tsv.reserved - 1 + FIRST_RESERVED;
          else {
            seminfo->ts = ts;
            return TK_NAME;
          }
        }
        else {
          int c = ls->current;
          next(ls);
          return c;
        }
      }
    }
  }
}

void luaX_next(LexState *ls) {
  ls->lastline = ls->linenumber;
  if (ls->lookahead.token != TK_EOS) {
    ls->t = ls->lookahead;
    ls->lookahead.token = TK_EOS;
  }
  else
    ls->t.token = llex(ls, &ls->t.seminfo);
}

void luaX_lookahead(LexState *ls) {
  ls->lookahead.token = llex(ls, &ls->lookahead.seminfo);
}
