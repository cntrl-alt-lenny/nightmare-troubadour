/* Records of overlay 6 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV006_SHARED_H_
#define GAME_OV006_SHARED_H_

#include "types.h"

typedef struct Ov006NodeEntry Ov006NodeEntry;
typedef struct Ov006NodeEntry_2 Ov006NodeEntry_2;
typedef struct Ov006_021bc9d8_2 Ov006_021bc9d8_2;
typedef struct Ov006_021bd748 Ov006_021bd748;
typedef struct Ov006_021bf234 Ov006_021bf234;

typedef struct Ov006_021bb7dc {
    void *script;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    u8 pad38[8];
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    void *unk54;
    void *unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    Ov006NodeEntry *unk6C;
    int unk70;
    int unk74;
} Ov006_021bb7dc;                   /* 0x78 bytes */

struct Ov006NodeEntry {
    Ov006_021bd748 *node;
    int depth;
};                                  /* 0x8 bytes */

struct Ov006_021bd748 {
    Ov006_021bd748 *parent;
    Ov006_021bd748 *child;
    int unk8;
    Ov006_021bd748 *next;
    Ov006_021bf234 *unk10;
    short id;
    u16 unk16_0 : 1;
    u16 unk16_1 : 1;
};                                  /* 0x18 bytes */

/* data_ov006_021c03f4 */
typedef struct Ov006_021c03f4 {
    void *script;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    u8 pad18[0x28];
    union {
        int id;
        char *data;
    } unk40;
    u8 pad44[0x10];
    int unk54;
} Ov006_021c03f4;                   /* 0x58 bytes */

typedef struct Ov006_021bc9d8 {
    u8 pad0[0x24];
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    u8 pad38[0x14];
    int unk4C;
    int unk50;
    void *unk54;
    void *unk58;
    u8 pad5C[0x10];
    Ov006NodeEntry_2 *unk6C;
    int unk70;
    int unk74;
} Ov006_021bc9d8;                   /* 0x78 bytes */

struct Ov006NodeEntry_2 {
    Ov006_021bc9d8_2 *node;
    int depth;
};                                  /* 0x8 bytes */

struct Ov006_021bc9d8_2 {
    int unk0;
    Ov006_021bc9d8_2 *child;
    int unk8;
    Ov006_021bc9d8_2 *next;
    u8 pad10[4];
    short id;
    u16 unk16_0 : 1;
    u16 unk16_1 : 1;
};                                  /* 0x18 bytes */

/* data_ov006_021bf234 */
struct Ov006_021bf234 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
};                                  /* 0x10 bytes */

extern Ov006_021bf234 data_ov006_021bf234[];
extern Ov006_021bb7dc data_ov006_021c0370;
extern Ov006_021c03f4 data_ov006_021c03f4;

#endif /* GAME_OV006_SHARED_H_ */
