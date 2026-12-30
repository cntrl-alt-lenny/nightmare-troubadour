/* Records of overlay 4 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV004_SHARED_H_
#define GAME_OV004_SHARED_H_

#include "game/types.h"
#include "../game/script_player.h"

typedef struct Ov004_021bb7d0 {
    Script *script;
    int unk4, unk8, unkC, unk10, unk14, unk18, unk1C;
    int unk20, unk24, unk28, unk2C, unk30, unk34;
    int unk38[8];
    int unk58, unk5C, unk60, unk64;
} Ov004_021bb7d0;                   /* 0x68 bytes */

/* data_ov004_021bca94 */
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

/* data_ov004_021bc3f8 */
typedef struct Ov004_021be730 {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Ov004_021be730;                   /* 0x14 bytes */

/* data_ov004_021bc588 */
typedef struct Ov004_021be8c0 {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Ov004_021be8c0;                   /* 0x14 bytes */

extern Ov004_021be730 data_ov004_021bc3f8[][5];
extern Ov004_021be8c0 data_ov004_021bc588[][5];
extern Ov004_021bb7d0 data_ov004_021bc9f0;
extern Ov004_021bd310 data_ov004_021bca64;
extern Ov004_021bedd4 data_ov004_021bca94;
extern int func_ov004_021bb828(Ov004_021bedd4 *self, int value);

extern int func_ov004_021baeb4(Ov004_021bb7d0 *self);


extern int func_ov004_021bb6fc(Ov004_021bd310 *self);

extern int func_ov004_021bb864(Ov004_021bedd4 *self);

extern int func_ov004_021bb834(Ov004_021bedd4 *self);

extern int func_ov004_021bb798(Ov004_021bd310 *self);

extern int func_ov004_021bb97c(Ov004_021bedd4 *self);

extern int func_ov004_021bb7cc(Ov004_021bd310 *self);

extern int func_ov004_021bb9b8(Ov004_021bedd4 *self);



extern int func_ov004_021bb680(Ov004_021bd310 *self, int index);



extern int func_ov004_021b9d30(Ov004_021bb7d0 *self);

extern int func_ov004_021bb000(Ov004_021bd310 *self);

extern int func_ov004_021bb4b8(Ov004_021bd310 *self);

extern int func_ov004_021bb1d0(Ov004_021bd310 *self);

#endif /* GAME_OV004_SHARED_H_ */
