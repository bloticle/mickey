#ifndef INFTREES_H
#define INFTREES_H

typedef struct {
    unsigned char op;           /* operation, extra bits, table bits */
    unsigned char bits;         /* bits in this part of the code */
    unsigned short val;         /* offset in table or code value */
} code;

#define ENOUGH_LENS 852
#define ENOUGH_DISTS 592
#define ENOUGH (ENOUGH_LENS+ENOUGH_DISTS)

typedef enum {
    CODES,
    LENS,
    DISTS
} codetype;

int inflate_table OF((codetype type, unsigned short *lens,
                      unsigned codes, code * *table,
                      unsigned *bits, unsigned short *work));

#endif
