/* Records of overlay 10 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV010_SHARED_H_
#define GAME_OV010_SHARED_H_

#include "game/types.h"
#include "../game/script_player.h"
#include "../game/scene2d.h"
#include "../game/main_shared.h"

typedef struct Ov010_021bf204 {
    Script *script;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int perMille, owned, isAllCards;
    int unk2c;
    int unk30;
    int unk34;
    TextState unk38;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
} Ov010_021bf204;                   /* 0x84 bytes */

typedef struct Ov010_021bbeb0 {
    Script *script;
    void *unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    u8 pad28[4];
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50[0x17];
    int unkac[0x17];
    int unk108[0x2e];
    int unk1c0[60];
    int *unk2b0;
    int unk2B4;
    int unk2b8;
    char unk2bc[0x20];
    char unk2dc[0x20];
    char unk2fc[0x48][0x20];
} Ov010_021bbeb0;                   /* 0xbfc bytes */

typedef struct Ov010_021bea8c {
    Script *script;
    int state;
    int unk8;
    int card;
    int shownModel;
    int timer;
    int isSecondView;
    int viewChanged;
} Ov010_021bea8c;                   /* 0x20 bytes */

extern Ov010_021bea8c data_ov010_021be404;

/* data_ov010_021bd650 */
typedef struct Ov010_021bfa88 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Ov010_021bfa88;                   /* 0x10 bytes */

/* data_ov010_021bd6e8 */
typedef struct Ov010_021bfb20 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Ov010_021bfb20;                   /* 0x10 bytes */

extern Ov010_021bfa88 data_ov010_021bd650[];
extern Ov010_021bfb20 data_ov010_021bd6e8[];
extern Ov010_021bf204 data_ov010_021be430;
extern int func_ov010_021bc708(Ov010_021bea8c *self, int value);
extern int func_ov010_021bc724(Ov010_021bea8c *self, int value);
extern int func_ov010_021bc700(Ov010_021bea8c *self);
extern int func_ov010_021bc71c(Ov010_021bea8c *self);
extern int func_ov010_021bc528(Ov010_021bea8c *view);
extern int func_ov010_021b9d8c(Ov010_021bbeb0 *arg0, int arg1);
extern int func_ov010_021bce3c(Ov010_021bf204 *self, int value);
extern int func_ov010_021bceb0(Ov010_021bf204 *self, int value);
extern int func_ov010_021ba0c0(void *arg0);

extern Main_0206c0e0 *func_ov010_021bc4d8(void *unused, int cardId);

extern int func_ov010_021ba0f4(Ov010_021bbeb0 *arg0);
extern int func_ov010_021bc814(Ov010_021bea8c *self);
extern int func_ov010_021bc86c(Ov010_021bf204 *info);
extern int func_ov010_021bcbc8(Ov010_021bf204 *self);
extern int func_ov010_021bccec(Ov010_021bf204 *unused);

extern int func_ov010_021bc738(Ov010_021bea8c *holder);

extern int func_ov010_021bd0e8(Ov010_021bf204 *self);

extern int func_ov010_021bd0b8(Ov010_021bf204 *self);

extern int func_ov010_021bc218(Ov010_021bbeb0 *arg0);

extern int func_ov010_021bd394(Ov010_021bf204 *arg0);

extern void func_ov010_021bd3f0(Ov010_021bf204 *self);

extern int func_ov010_021ba190(Ov010_021bbeb0 *arg0, int show);


extern int func_ov010_021bcf44(Ov010_021bf204 *record, int value);

extern int func_ov010_021b9e70(Ov010_021bbeb0 *self);


extern int func_ov010_021bcdd8(Ov010_021bf204 *self, int show);

extern int func_ov010_021bcf08(Ov010_021bf204 *self, int value);

extern int func_ov010_021bcf3c(Ov010_021bf204 *self);

#endif /* GAME_OV010_SHARED_H_ */
