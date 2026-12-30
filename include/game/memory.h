#ifndef GAME_MEMORY_H_
#define GAME_MEMORY_H_

#include "types.h"

/* func_02006c74 records two indices. Group numbers belong to allocations. */
typedef struct {
    int unk00, unk04;
    int unk08, unk0c;
    u32 : 1, pending : 1, : 30;
    int (*start)(void);
    char unk18[0x8];
} MemoryState;                      /* 0x20 bytes */

/* The state of the unpacking of a file in chunks, which can end anywhere in the packed data. */
typedef struct Unpacker {
    u8 *dst;                        /* where the next byte goes */
    int remaining;                  /* unpacked bytes to come */
    u16 unk08;
    u8 unk0a;
    u8 flags, flagsLeft;            /* 0x0b: one bit for each item, the top one first */
    u8 copyStart, hasCopyStart;     /* 0x0d: the first byte of a copy, when it has been read */
} Unpacker;                         /* 0x10 bytes */

extern void func_020074b8(void);

#endif /* GAME_MEMORY_H_ */
