/* Records of overlay 10 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV010_SHARED_H_
#define GAME_OV010_SHARED_H_

#include "types.h"
#include "game/script_player.h"

typedef struct Ov010_021bf204 {
    Script *script;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    u8 pad20[0x10];
    int unk30;
    u8 pad34[0x3c];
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
    u8 pad24[8];
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    u8 pad44[4];
    int unk48;
    int unk4c;
    int unk50[0x17];
    int unkac[0x17];
    int unk108[0x6a];
    void *unk2b0;
    int unk2B4;
    u8 pad2B8[4];
    char unk2bc[0x20];
    char unk2dc[0x20];
    char unk2fc[0x48][0x20];
} Ov010_021bbeb0;                   /* 0xbfc bytes */

typedef struct Ov010_021bea8c {
    Script *script;
    int state;
    int timer;
} Ov010_021bea8c;                   /* 0xc bytes */

/* data_ov010_021bfa88 */
typedef struct Ov010_021bfa88 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Ov010_021bfa88;                   /* 0x10 bytes */

/* data_ov010_021bfb20 */
typedef struct Ov010_021bfb20 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Ov010_021bfb20;                   /* 0x10 bytes */

extern Ov010_021bfa88 data_ov010_021bfa88[];
extern Ov010_021bfb20 data_ov010_021bfb20[];
extern Ov010_021bf204 data_ov010_021c0870;

#endif /* GAME_OV010_SHARED_H_ */
