#ifndef ZUTIL_H
#define ZUTIL_H

#include "zlib.h"

typedef unsigned char  uch;
typedef uch uchf;
typedef unsigned short ush;
typedef ush ushf;
typedef unsigned long  ulg;

extern const char * const z_errmsg[10];

#define ERR_MSG(err) z_errmsg[Z_NEED_DICT-(err)]
#define ERR_RETURN(strm,err) \
  return (strm->msg = (char*)ERR_MSG(err), (err))

#define ZALLOC(strm, items, size) \
           (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define PRESET_DICT 0x20
#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#define zmemcpy memcpy
#define zmemzero(dest, len) memset(dest, 0, len)

voidpf zcalloc OF((voidpf opaque, unsigned items, unsigned size));
void   zcfree  OF((voidpf opaque, voidpf ptr));

#endif
