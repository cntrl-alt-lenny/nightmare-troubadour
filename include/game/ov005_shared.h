/* Records of overlay 5 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV005_SHARED_H_
#define GAME_OV005_SHARED_H_

#include "types.h"
#include "game/scene2d.h"
#include "game/script_player.h"

/* data_ov005_021c0a94 */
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

/* data_ov005_021c0ef4 */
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

/* data_ov005_021c0508 */
typedef struct Ov005_021c0508 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Ov005_021c0508;                   /* 0x10 bytes */

/* data_ov005_021c087c */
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

extern Ov005_021c0508 data_ov005_021c0508[];
extern Ov005_021c087c data_ov005_021c087c;
extern Ov005_021c0a94 data_ov005_021c0a94;
extern Ov005_021c0ef4 data_ov005_021c0ef4;
extern int func_ov005_021bdb54(Ov005_021c087c *self);
extern int func_ov005_021be334(Ov005_021c0a94 *self, int type);
extern int func_ov005_021be414(Ov005_021c0a94 *self, int type);
extern int func_ov005_021be4f8(Ov005_021c0a94 *arg0, int type);
extern int func_ov005_021be5d8(Ov005_021c0a94 *arg0);
extern int func_ov005_021beffc(Ov005_021c0a94 *holder, int row);
extern int func_ov005_021bed7c(Ov005_021c0a94 *arg0);
extern int func_ov005_021beb4c(Ov005_021c0a94 *arg0, int show);
extern int func_ov005_021bfd54(Ov005_021c0ef4 *self, int arg1, int arg2);
extern int func_ov005_021bbba8(Ov005_021c087c *self);
extern int func_ov005_021be238(void *unused);
extern int func_ov005_021be2b4(void *unused);
extern int func_ov005_021bb7d8(Ov005_021c087c *self);
extern int func_ov005_021bbca0(Ov005_021c087c *self);
extern int func_ov005_021bbd9c(Ov005_021c087c *self, int value);
extern int func_ov005_021bc030(Ov005_021c087c *self);
extern int func_ov005_021bc1e0(Ov005_021c087c *self);
extern int func_ov005_021bc688(Ov005_021c087c *self);
extern int func_ov005_021bc740(Ov005_021c087c *self);
extern int func_ov005_021bccc0(Ov005_021c087c *self);
extern int func_ov005_021bcef0(Ov005_021c087c *self);
extern int func_ov005_021bd700(Ov005_021c087c *self);
extern int func_ov005_021bf8ac(Ov005_021c0ef4 *self);
extern int func_ov005_021bfd3c(Ov005_021c0ef4 *self, int value);
extern int func_ov005_021bfd48(Ov005_021c0ef4 *self, int value);
extern int func_ov005_021bba00(Ov005_021c087c *self);
extern int func_ov005_021bbed0(void *self, int show);

extern Ov005_021bf1e8 data_ov005_021c0b60;

extern int func_ov005_021bf824(Script **handle);

extern int func_ov005_021bf850(Ov005_021bf1e8 *self);

extern char data_ov005_021c0b6c[][0x20];

extern int func_ov005_021bea54(Ov005_021c0a94 *unusedState);
extern int func_ov005_021bf198(Ov005_021c0a94 *self);
extern int func_ov005_021bf9ac(Ov005_021c0ef4 *self, int arg1);
extern int func_ov005_021bfae4(Ov005_021c0ef4 *self);
extern int func_ov005_021bfbec(Ov005_021c0ef4 *unused);

extern int func_ov005_021bf088(Ov005_021c0a94 *self);

extern int func_ov005_021bf6ec(Ov005_021bf1e8 *self);

extern int func_ov005_021bfe3c(Ov005_021c0ef4 *self);

extern int func_ov005_021bf160(Ov005_021c0a94 *self);

extern int func_ov005_021c00a4(Ov005_021c0ef4 *arg0);

extern int func_ov005_021c0100(Ov005_021c0ef4 *self);

extern u32 func_ov005_021bb7a8(Ov005_021c087c *self);

extern int func_ov005_021be974(Ov005_021c0a94 *arg0);

extern int func_ov005_021bec60(Ov005_021c0a94 *self);

extern int func_ov005_021bebb4(Ov005_021c0a94 *arg0);

extern int func_ov005_021bf4cc(Ov005_021bf1e8 *self);

extern int func_ov005_021bf3d8(Ov005_021bf1e8 *self);

extern int func_ov005_021bf1e8(Ov005_021bf1e8 *self);

extern int func_ov005_021bfcd8(Ov005_021c0ef4 *self, int show);

#endif /* GAME_OV005_SHARED_H_ */
