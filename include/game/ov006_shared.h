/* Records of overlay 6 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV006_SHARED_H_
#define GAME_OV006_SHARED_H_

#include "types.h"
#include "game/scene2d.h"

typedef struct Ov006NodeEntry Ov006NodeEntry;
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
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    Ov006_021bd748 *unk54;
    Ov006_021bd748 *unk58;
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
    Ov006_021bd748 *prev;
    Ov006_021bd748 *next;
    Ov006_021bf234 *unk10;
    short id;
    union {
        u16 flags;
        struct {
            u16 unk16_0 : 1;
            u16 unk16_1 : 1;
        };
    };
};                                  /* 0x18 bytes */

/* data_ov006_021c03f4 */
typedef struct Ov006_021c03f4 {
    void *script;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    TextState text;                 /* 0x18 */
    char *unk4C;
    char *unk50;
    int unk54;
} Ov006_021c03f4;                   /* 0x58 bytes */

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
extern void *func_ov006_021bcf00(Ov006_021bb7dc *self, int arg);
extern int func_ov006_021bd00c(Ov006_021bb7dc *self);
extern int func_ov006_021bcf20(void *self, Ov006_021bd748 *node, Ov006_021bd748 *added, int depth);
extern Ov006_021bd748 *func_ov006_021bcfac(Ov006_021bb7dc *unusedMenu);

extern int func_ov006_021bb794(Ov006_021bb7dc *self);
extern int func_ov006_021bba3c(Ov006_021bb7dc *self);
extern int func_ov006_021bc7d0(Ov006_021bb7dc *self);
extern int func_ov006_021bc8c0(Ov006_021bb7dc *unused);
extern int func_ov006_021be79c(Ov006_021c03f4 *self);
extern int func_ov006_021be8b4(Ov006_021c03f4 *self, int flag);
extern int func_ov006_021beaf8(Ov006_021c03f4 *self);
extern int func_ov006_021bf034(Ov006_021c03f4 *self);

extern int func_ov006_021be41c(Ov006_021bb7dc *self);

extern int func_ov006_021bee04(Ov006_021c03f4 *self);

extern int func_ov006_021be6b8(Ov006_021bb7dc *self);

extern int func_ov006_021beffc(Ov006_021c03f4 *self);

extern int func_ov006_021be710(Ov006_021bb7dc *self);

extern int func_ov006_021bc9d8(Ov006_021bb7dc *self, Ov006_021bd748 *node, int store, int depth);

extern int func_ov006_021bca84(Ov006_021bb7dc *self, int arg);

extern int func_ov006_021bed94(Ov006_021c03f4 *self, int arg1);

extern int func_ov006_021bcac0(Ov006_021bb7dc *self);

extern int func_ov006_021bb9bc(Ov006_021bb7dc *self);

extern int func_ov006_021bc138(Ov006_021bb7dc *self);

extern int func_ov006_021bb7dc(Ov006_021bb7dc *self);

extern int func_ov006_021bcc84(Ov006_021bb7dc *self);

extern int func_ov006_021bd510(Ov006_021bb7dc *self);

extern int func_ov006_021bd43c(Ov006_021bb7dc *self, int arg1);

extern int func_ov006_021bc970(Ov006_021bb7dc *arg0, int show);

extern int func_ov006_021be27c(Ov006_021bb7dc *self);

extern int func_ov006_021be1b0(Ov006_021bb7dc *self);

extern int func_ov006_021bb8a8(Ov006_021bb7dc *self);

extern int func_ov006_021bd8bc(Ov006_021bb7dc *self);

extern int func_ov006_021bd854(Ov006_021bb7dc *self);

extern int func_ov006_021bd748(Ov006_021bb7dc *self);

extern int func_ov006_021becec(Ov006_021c03f4 *self);

extern int func_ov006_021beb94(Ov006_021c03f4 *self, int show);

extern int func_ov006_021bebf8(Ov006_021c03f4 *self);

#endif /* GAME_OV006_SHARED_H_ */
