#ifndef ZCONF_H
#define ZCONF_H

#define ZEXPORT
#define ZEXTERN extern
#define local static

typedef unsigned char  Byte;
typedef unsigned int   uInt;
typedef unsigned long  uLong;
typedef Byte           Bytef;
typedef char           charf;
typedef int            intf;
typedef uInt           uIntf;
typedef uLong          uLongf;
typedef void const *   voidpc;
typedef void *         voidpf;
typedef void *         voidp;
typedef unsigned long  z_crc_t;

#ifndef Z_NULL
#  define Z_NULL  0
#endif

#define OF(args) args

#endif
