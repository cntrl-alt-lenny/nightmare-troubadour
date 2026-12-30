/* Records of overlay 5 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV005_SHARED_H_
#define GAME_OV005_SHARED_H_

#include "game/types.h"
#include "../game/scene2d.h"
#include "../game/script_player.h"

/* data_ov005_021be8f4 */
typedef struct Ov005_021c0a94 {
    Script *script;
    int unk4;
    int unk8;
    char unkc[5][0x20];
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
} Ov005_021c0a94;                   /* 0xc0 bytes */

/* data_ov005_021bed54 */
typedef struct Ov005_021c0ef4 {
    Script *script;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    TextState text;                 /* 0x34 */
    int unk68;
    int unk6c;
    int unk70;
} Ov005_021c0ef4;                   /* 0x74 bytes */

/* The old index is copied as a record when the selection changes. */
typedef struct {
    int value;
} Ov005Index;

typedef struct Ov005_021bf1e8 {
    Script *script;
    int unk4;
    int unk8;
    char unkc[0x14][0x20];
    char unk28c[0x20];
    char unk2ac[6][0x20];
    int unk36c;
    Ov005Index unk370;
    Ov005Index unk374;
    int unk378;
    u8 pad37C[4];
    int unk380;
    int unk384;
} Ov005_021bf1e8;                   /* 0x388 bytes */

/* data_ov005_021be398 */
typedef struct Ov005_021c0508 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Ov005_021c0508;                   /* 0x10 bytes */

/* data_ov005_021be6dc */
typedef struct Ov005_021c087c {
    Script *script;
    int unk4, unk8, unkC, unk10;
    char unk14[5][0x20];
    int unkb4[20];
    u32 unk104[20];
    int unk154[20];
    int unk1a4, unk1a8, unk1ac;
    union {
        struct {
            int unk1b0;
            int unk1b4[5];
        };
        int displayValues[6];       /* The first line uses zero, followed by five card ids. */
    };
    int unk1c8, unk1cc, unk1d0, unk1d4, unk1d8, unk1dc;
    int unk1e0, unk1e4, unk1e8, unk1ec, unk1f0;
    u32 unk1f4, unk1f8;
    int unk1fc, unk200, unk204, unk208;
} Ov005_021c087c;                   /* 0x20c bytes */

extern Ov005_021c0508 data_ov005_021be398[];
extern Ov005_021c087c data_ov005_021be6dc;
extern Ov005_021c0a94 data_ov005_021be8f4;
extern Ov005_021c0ef4 data_ov005_021bed54;
extern int func_ov005_021bc26c(Ov005_021c0a94 *self, int type);
extern int func_ov005_021bc34c(Ov005_021c0a94 *self, int type);
extern int func_ov005_021bc430(Ov005_021c0a94 *arg0, int type);
extern int func_ov005_021bc510(Ov005_021c0a94 *arg0);
extern int func_ov005_021bcee0(Ov005_021c0a94 *holder, int row);
extern int func_ov005_021bca58(Ov005_021c0a94 *arg0, int show);
extern int func_ov005_021bdc08(Ov005_021c0ef4 *self, int arg1, int arg2);
extern int func_ov005_021b9ae0(Ov005_021c087c *self);
extern int func_ov005_021bc170(void *unused);
extern int func_ov005_021bc1ec(void *unused);
extern int func_ov005_021b9738(Ov005_021c087c *self);
extern int func_ov005_021b9bd8(Ov005_021c087c *self);
extern int func_ov005_021b9cd4(Ov005_021c087c *self, int value);
extern int func_ov005_021b9f68(Ov005_021c087c *self);
extern int func_ov005_021ba5c0(Ov005_021c087c *self);
extern int func_ov005_021babf8(Ov005_021c087c *self);
extern int func_ov005_021bae28(Ov005_021c087c *self);
extern int func_ov005_021bb638(Ov005_021c087c *self);
extern int func_ov005_021bd790(Ov005_021c0ef4 *self);
extern int func_ov005_021bdbf0(Ov005_021c0ef4 *self, int value);
extern int func_ov005_021bdbfc(Ov005_021c0ef4 *self, int value);

extern Ov005_021bf1e8 data_ov005_021be9c0;

extern int func_ov005_021bd708(Script **handle);

extern int func_ov005_021bd734(Ov005_021bf1e8 *self);

extern char data_ov005_021be9cc[][0x20];

extern int func_ov005_021bc960(Ov005_021c0a94 *unusedState);
extern int func_ov005_021bd07c(Ov005_021c0a94 *self);
extern int func_ov005_021bd998(Ov005_021c0ef4 *self);
extern int func_ov005_021bdaa0(Ov005_021c0ef4 *unused);

extern int func_ov005_021bcf6c(Ov005_021c0a94 *self);

extern int func_ov005_021bd5d0(Ov005_021bf1e8 *self);

extern int func_ov005_021bdcf0(Ov005_021c0ef4 *self);

extern int func_ov005_021bd044(Ov005_021c0a94 *self);

extern int func_ov005_021bdf58(Ov005_021c0ef4 *arg0);

extern int func_ov005_021bdfb4(Ov005_021c0ef4 *self);

extern u32 func_ov005_021b9708(Ov005_021c087c *self);


extern int func_ov005_021bcb6c(Ov005_021c0a94 *self);

extern int func_ov005_021bcac0(Ov005_021c0a94 *arg0);

extern int func_ov005_021bd3b0(Ov005_021bf1e8 *self);

extern int func_ov005_021bd2bc(Ov005_021bf1e8 *self);

extern int func_ov005_021bd0cc(Ov005_021bf1e8 *self);

extern int func_ov005_021bdb8c(Ov005_021c0ef4 *self, int show);

#endif /* GAME_OV005_SHARED_H_ */
