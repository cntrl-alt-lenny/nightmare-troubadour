/* Records of overlay 4 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV004_SHARED_H_
#define GAME_OV004_SHARED_H_

#include "types.h"
#include "game/script_player.h"

typedef struct Ov004_021bb7d0 {
    Script *script;
    int unk4, unk8, unkC, unk10, unk14, unk18, unk1C;
    int unk20, unk24, unk28, unk2C, unk30, unk34;
    int unk38[8];
    int unk58, unk5C, unk60, unk64;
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

/* data_ov004_021be8c0 */
typedef struct Ov004_021be8c0 {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Ov004_021be8c0;                   /* 0x14 bytes */

extern Ov004_021be730 data_ov004_021be730[][5];
extern Ov004_021be8c0 data_ov004_021be8c0[][5];
extern Ov004_021bb7d0 data_ov004_021bed30;
extern Ov004_021bd310 data_ov004_021beda4;
extern Ov004_021bedd4 data_ov004_021bedd4;
extern int func_ov004_021bccfc(Ov004_021bb7d0 *self);
extern int func_ov004_021bb840(Ov004_021bb7d0 *self);
extern int func_ov004_021bba14(Ov004_021bb7d0 *self);
extern int func_ov004_021bc36c(Ov004_021bb7d0 *self);
extern int func_ov004_021bc80c(Ov004_021bb7d0 *self);
extern int func_ov004_021bdb38(Ov004_021bedd4 *self, int value);

extern int func_ov004_021bd180(Ov004_021bb7d0 *self);
extern int func_ov004_021bd1dc(Ov004_021bd310 *self, char *string, int arg);

extern int func_ov004_021bcea4(Ov004_021bb7d0 *self);

extern int func_ov004_021bda0c(Ov004_021bd310 *self);

extern int func_ov004_021bdb74(Ov004_021bedd4 *self);

extern int func_ov004_021bdb44(Ov004_021bedd4 *self);

extern int func_ov004_021bdaa8(Ov004_021bd310 *self);

extern int func_ov004_021bdc8c(Ov004_021bedd4 *self);

extern int func_ov004_021bdadc(Ov004_021bd310 *self);

extern int func_ov004_021bdcc8(Ov004_021bedd4 *self);

extern int func_ov004_021bb7d0(Ov004_021bb7d0 *self, int arg);

extern int func_ov004_021bc284(Ov004_021bb7d0 *self);

extern int func_ov004_021bd990(Ov004_021bd310 *self, int index);

extern int func_ov004_021bbe64(Ov004_021bb7d0 *self);

extern int func_ov004_021bc0e0(Ov004_021bb7d0 *self);

extern int func_ov004_021bbf90(Ov004_021bb7d0 *self);

extern int func_ov004_021bd310(Ov004_021bd310 *self);

extern int func_ov004_021bd7c8(Ov004_021bd310 *self);

extern int func_ov004_021bd4e0(Ov004_021bd310 *self);

#endif /* GAME_OV004_SHARED_H_ */
