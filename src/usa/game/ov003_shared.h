/* Records of overlay 3 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV003_SHARED_H_
#define GAME_OV003_SHARED_H_

#include "game/types.h"
#include "../game/script_player.h"
#include "../game/scene2d.h"

typedef struct Ov003_021b6be8PartC {
    char unk0[0x20];
    int unk20;
    int unk24;
} Ov003_021b6be8PartC;              /* 0x28 bytes */

/* data_ov003_021b9184 */
typedef struct Ov003_021bb224 {
    void *unk0;
    void *unk4;
    int unk8;
    union {
        Ov003_021b6be8PartC entries[2];
        struct {
            u8 padC_1[0x50];
            int unk5C;
            int unk60;
        };
    };
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94, unk98;
    u8 pad9C[4];
    TextState unkA0;
    int unkD4;
    int unkd8;
    u8 padDC[4];
} Ov003_021bb224;                   /* 0xe0 bytes */

/* data_ov003_021b9308 */
typedef struct Ov003_021bb3a8 {
    Script *script;
    int state;
    int timer;
    int unkC, unk10, unk14, unk18, unk1C;
} Ov003_021bb3a8;

typedef struct Ov003_021b6be8 {
    Script *unk0;
    int unk4;
    int unk8;
    Ov003_021b6be8PartC unkC[0x46];
    int unkAFC;
    int unkB00;
    int unkB04;
} Ov003_021b6be8;                   /* 0xb08 bytes */

typedef struct Ov003_021b8e4c {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
} Ov003_021b8e4c;                   /* 0x1c bytes */

typedef struct Ov003ScrollBarPart14 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Ov003ScrollBarPart14;             /* 0x8 bytes */

/* data_ov003_021b9270 */
typedef struct Ov003ScrollBar {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    Ov003ScrollBarPart14 unk14[5];
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
} Ov003ScrollBar;                   /* 0x5c bytes */

extern Ov003_021bb224 data_ov003_021b9184;
extern Ov003ScrollBar data_ov003_021b9270;
extern Ov003_021b8e4c data_ov003_021b92d8;
extern Ov003_021bb3a8 data_ov003_021b9308;
extern int func_ov003_021b53c0(Ov003_021bb224 *self, int visible);
extern int func_ov003_021b54d0(Ov003_021bb224 *self, int next);
extern int func_ov003_021b5948(Ov003_021bb224 *self);
extern int func_ov003_021b5950(Ov003_021bb224 *self, int value);
extern int func_ov003_021b5970(Ov003_021bb224 *self, int show);
extern char *func_ov003_021b59d4(Ov003_021bb224 *record);
extern int func_ov003_021b59dc(Ov003_021bb224 *self, int shown);
extern int func_ov003_021b5a6c(Ov003_021bb224 *self, int card);
extern int func_ov003_021b5dbc(Ov003_021bb224 *self, int mode);
extern int func_ov003_021b6dac(Ov003_021b8e4c *self);
extern int func_ov003_021b4680(Ov003_021b6be8 *self);

extern int func_ov003_021b6e64(Ov003_021b8e4c *self);

extern int func_ov003_021b4f18(Ov003_021bb224 *self, int index);
extern int func_ov003_021b4fe4(Ov003_021bb224 *self, int index);
extern int func_ov003_021b56f4(Ov003_021bb224 *self);
extern int func_ov003_021b57f0(Ov003_021bb224 *self);
extern int func_ov003_021b7208(Ov003_021bb3a8 *self);

extern int func_ov003_021b4de8(Ov003_021b6be8 *self);

extern int func_ov003_021b5bbc(Ov003_021bb224 *self);

extern int func_ov003_021b5b70(Ov003_021bb224 *self);

extern int func_ov003_021b5d78(Ov003_021bb224 *arg0);

extern int func_ov003_021b4b48(Ov003_021b6be8 *self);

extern int func_ov003_021b50b4(Ov003_021bb224 *self);

extern int func_ov003_021b5678(Ov003_021bb224 *self);

extern int func_ov003_021b765c(Ov003_021bb3a8 *holder);

extern int func_ov003_021b75d4(Ov003_021bb3a8 *holder);

extern int func_ov003_021b5a50(Ov003_021bb224 *self, int value);

extern int func_ov003_021b5fbc(Ov003ScrollBar *self);

extern int func_ov003_021b6a14(Ov003ScrollBar *bar);

extern int func_ov003_021b6d54(Ov003_021b8e4c *arg0, int arg1, int arg2, int arg3);

#endif /* GAME_OV003_SHARED_H_ */
