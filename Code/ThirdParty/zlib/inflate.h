#ifndef INFLATE_H
#define INFLATE_H

#include "inftrees.h"

#ifndef NO_GZIP
#  define GUNZIP
#endif

typedef enum {
    HEAD,       /* i: waiting for magic header */
    FLAGS,      /* i: waiting for method and flags (gzip) */
    TIME,       /* i: waiting for modification time (gzip) */
    OS,         /* i: waiting for extra flags and operating system (gzip) */
    EXLEN,      /* i: waiting for extra length (gzip) */
    EXTRA,      /* i: waiting for extra bytes (gzip) */
    NAME,       /* i: waiting for end of file name (gzip) */
    COMMENT,    /* i: waiting for end of comment (gzip) */
    HCRC,       /* i: waiting for header crc (gzip) */
    DICTID,     /* i: waiting for dictionary check value */
    DICT,       /* waiting for inflateSetDictionary() call */
        TYPE,       /* i: waiting for type bits, including last-flag bit */
        TYPEDO,     /* i: same, but skip check to exit inflate on new block */
        STORED,     /* i: waiting for stored size (length and complement) */
        COPY_,      /* i/o: same as COPY below, but only first time in */
        COPY,       /* i/o: waiting for input or output to copy stored block */
        TABLE,      /* i: waiting for dynamic block table lengths */
        LENLENS,    /* i: waiting for code length code lengths */
        CODELENS,   /* i: waiting for length/lit and distance code lengths */
            LEN_,       /* i: same as LEN below, but only first time in */
            LEN,        /* i: waiting for length/lit/eob code */
            LENEXT,     /* i: waiting for length extra bits */
            DIST,       /* i: waiting for distance code */
            DISTEXT,    /* i: waiting for distance extra bits */
            MATCH,      /* o: waiting for output space to copy string */
            LIT,        /* o: waiting for output space to write literal */
    CHECK,      /* i: waiting for 32-bit check value */
    LENGTH,     /* i: waiting for 32-bit length (gzip) */
    DONE,       /* finished check, done -- remain here until reset */
    BAD,        /* got a data error -- remain here until reset */
    MEM,        /* got an inflate() memory error -- remain here until reset */
    SYNC        /* looking for synchronization bytes to restart inflate() */
} inflate_mode;

struct inflate_state {
    inflate_mode mode;          /* 0x0000 */
    int last;                   /* 0x0004 */
    int wrap;                   /* 0x0008 */
    int havedict;               /* 0x000C */
    int flags;                  /* 0x0010 */
    unsigned dmax;              /* 0x0014 */
    unsigned long check;        /* 0x0018 */
    unsigned long total;        /* 0x001C */
    gz_headerp head;            /* 0x0020 */
    unsigned wbits;             /* 0x0024 */
    unsigned wsize;             /* 0x0028 */
    unsigned whave;             /* 0x002C */
    unsigned wnext;             /* 0x0030 */
    unsigned char *window;      /* 0x0034 */
    unsigned long hold;         /* 0x0038 */
    unsigned bits;              /* 0x003C */
    unsigned length;            /* 0x0040 */
    unsigned offset;            /* 0x0044 */
    unsigned extra;             /* 0x0048 */
    code const *lencode;        /* 0x004C */
    code const *distcode;       /* 0x0050 */
    unsigned lenbits;           /* 0x0054 */
    unsigned distbits;          /* 0x0058 */
    unsigned ncode;             /* 0x005C */
    unsigned nlen;              /* 0x0060 */
    unsigned ndist;             /* 0x0064 */
    unsigned have;              /* 0x0068 */
    code *next;                 /* 0x006C */
    unsigned short lens[320];   /* 0x0070 */
    unsigned short work[288];   /* 0x02F0 */
    code codes[ENOUGH];         /* 0x0530 */
    int sane;                   /* 0x1BC0 */
    int back;                   /* 0x1BC4 */
    unsigned was;               /* 0x1BC8 */
};

#endif
