#ifndef ZLIB_H
#define ZLIB_H

#include "zconf.h"

#define ZLIB_VERSION "1.2.5"
#define ZLIB_VERNUM 0x1250

typedef voidpf (*alloc_func) OF((voidpf opaque, uInt items, uInt size));
typedef void   (*free_func)  OF((voidpf opaque, voidpf address));

struct internal_state;

typedef struct z_stream_s {
    Bytef    *next_in;     /* 0x00 */
    uInt     avail_in;     /* 0x04 */
    uLong    total_in;     /* 0x08 */

    Bytef    *next_out;    /* 0x0C */
    uInt     avail_out;    /* 0x10 */
    uLong    total_out;    /* 0x14 */

    char     *msg;         /* 0x18 */
    struct internal_state *state; /* 0x1C */

    alloc_func zalloc;     /* 0x20 */
    free_func  zfree;      /* 0x24 */
    voidpf     opaque;     /* 0x28 */

    int     data_type;     /* 0x2C */
    uLong   adler;         /* 0x30 */
    uLong   reserved;      /* 0x34 */
} z_stream;

typedef z_stream *z_streamp;

typedef struct gz_header_s {
    int     text;
    uLong   time;
    int     xflags;
    int     os;
    Bytef   *extra;
    uInt    extra_len;
    uInt    extra_max;
    Bytef   *name;
    uInt    name_max;
    Bytef   *comment;
    uInt    comm_max;
    int     hcrc;
    int     done;
} gz_header;

typedef gz_header *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#ifndef MAX_WBITS
#  define MAX_WBITS   15
#endif

#ifndef DEF_MEM_LEVEL
#  define DEF_MEM_LEVEL 8
#endif

ZEXTERN uLong ZEXPORT adler32 OF((uLong adler, const Bytef *buf, uInt len));
ZEXTERN uLong ZEXPORT crc32 OF((uLong crc, const Bytef *buf, uInt len));
ZEXTERN int ZEXPORT inflateReset OF((z_streamp strm));
ZEXTERN int ZEXPORT inflateReset2 OF((z_streamp strm, int windowBits));
ZEXTERN int ZEXPORT inflateInit2_ OF((z_streamp strm, int windowBits,
                                      const char *version, int stream_size));
ZEXTERN int ZEXPORT inflateInit_ OF((z_streamp strm,
                                     const char *version, int stream_size));
ZEXTERN int ZEXPORT inflate OF((z_streamp strm, int flush));
ZEXTERN int ZEXPORT inflateEnd OF((z_streamp strm));

#endif
