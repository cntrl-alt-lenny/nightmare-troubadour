#ifndef GAME_MEMORY_H_
#define GAME_MEMORY_H_

#include "game/types.h"

/* func_02006b98 records two indices. Group numbers belong to allocations. */
typedef struct MemoryBlock {
    void *block;
    u32 group : 8;
    int next : 24;
} MemoryBlock;

typedef struct MemoryState {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    u32 loaded : 1;
    u32 pending : 1;
    int (*start)(void);
    int unk18;
    MemoryBlock unk1c[0x400];
    int unk201c[6];
} MemoryState;                      /* 0x2034 bytes */

extern MemoryState data_020936a4;

/* The state of the unpacking of a file in chunks, which can end anywhere in the packed data. */
typedef struct Unpacker {
    u8 *dst;                        /* where the next byte goes */
    int remaining;                  /* unpacked bytes to come */
    u16 unk08;
    u8 unk0a;
    u8 flags, flagsLeft;            /* 0x0b: one bit for each item, the top one first */
    u8 copyStart, hasCopyStart;     /* 0x0d: the first byte of a copy, when it has been read */
} Unpacker;                         /* 0x10 bytes */

extern void func_020073dc(void);

#endif /* GAME_MEMORY_H_ */
