/* Records of overlay 4 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV004_SHARED_H_
#define GAME_OV004_SHARED_H_

#include "types.h"
#include "game/script_player.h"

typedef struct Ov004_021bb7d0 {
    Script *script;
    int unk4;
    int unk8;
    u8 padC[8];
    int unk14;
    int unk18;
    int unk1C;
    u8 pad20[8];
    int unk28;
    int unk2C;
    u8 pad30[4];
    int unk34;
    u8 pad38[0x24];
    int unk5C;
    int unk60;
    int unk64;
} Ov004_021bb7d0;                   /* 0x68 bytes */

/* data_ov004_021bedd4 */
typedef struct Ov004_021bedd4 {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Ov004_021bedd4;                   /* 0x10 bytes */

typedef struct Ov004_021bd310 {
    Script *script;
    int state;
    int timer;
    int unkC;
    unsigned int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
} Ov004_021bd310;                   /* 0x24 bytes */

/* data_ov004_021be730 */
typedef struct Ov004_021be730 {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Ov004_021be730;                   /* 0x14 bytes */

typedef struct Ov004_021bdaa8 {
    void *unk0;
} Ov004_021bdaa8;                   /* 0x4 bytes */

/* data_ov004_021be8c0 */
typedef struct Ov004_021be8c0 {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Ov004_021be8c0;                   /* 0x14 bytes */

/* data_ov004_021bed30 */
typedef struct Ov004_021bed30 {
    void *unk0;
    char pad4[8];
    int unkC;
    int unk10;
} Ov004_021bed30;

extern Ov004_021be730 data_ov004_021be730[][5];
extern Ov004_021be8c0 data_ov004_021be8c0[][5];
extern Ov004_021bed30 data_ov004_021bed30;
extern Ov004_021bdaa8 data_ov004_021beda4;
extern Ov004_021bedd4 data_ov004_021bedd4;

#endif /* GAME_OV004_SHARED_H_ */
