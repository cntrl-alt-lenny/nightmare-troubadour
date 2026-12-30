/* Records of overlay 7 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV007_SHARED_H_
#define GAME_OV007_SHARED_H_

#include "game/types.h"

/* data_ov007_021b6db0 */
typedef struct Ov007_021b8e90 {
    struct Script *script;
    int state, timer, unkC;
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
} Ov007_021b8e90;                   /* 0x30 bytes */

/* data_ov007_021b6dec */
typedef struct Ov007_021b8ecc {
    struct Script *script;
    int state, unk8, timer, unk10, unk14, unk18, unk1C;
    u32 unk20;
    int *unk24;
    int unk28;
    int unk2C[5], unk40[10], unk68[10];
    char unk90[6][0x20];
    int unk150[2], unk158, unk15C, unk160, unk164;
} Ov007_021b8ecc;                   /* 0x168 bytes */

extern Ov007_021b8e90 data_ov007_021b6db0;
extern Ov007_021b8ecc data_ov007_021b6dec;
extern int func_ov007_021b46b0(void *arg0, int row, int line);
extern int func_ov007_021b4874(Ov007_021b8e90 *arg0, int show);
extern int func_ov007_021b48dc(Ov007_021b8e90 *holder);
extern int func_ov007_021b4af0(Ov007_021b8e90 *holder);
extern int func_ov007_021b4ba0(Ov007_021b8e90 *holder);
extern int func_ov007_021b4c3c(Ov007_021b8e90 *self);
extern int func_ov007_021b4d68(Ov007_021b8ecc *arg0);
extern int func_ov007_021b4efc(Ov007_021b8ecc *arg0, int show);
extern int func_ov007_021b4f60(Ov007_021b8ecc *self);
extern int func_ov007_021b4f90(Ov007_021b8ecc *self);
extern int func_ov007_021b5044(Ov007_021b8ecc *self);
extern int func_ov007_021b50d8(Ov007_021b8ecc *arg0);
extern int func_ov007_021b5480(Ov007_021b8ecc *arg0);
extern int func_ov007_021b5780(Ov007_021b8ecc *self);
extern int func_ov007_021b5a98(Ov007_021b8ecc *self);
extern int func_ov007_021b5b58(Ov007_021b8ecc *self);

extern int func_ov007_021b47b0(Ov007_021b8e90 *arg0);
extern int func_ov007_021b4e24(Ov007_021b8ecc *arg0);

extern int func_ov007_021b4b98(Ov007_021b8e90 *unusedState);

extern int func_ov007_021b5a90(Ov007_021b8ecc *unusedState);

extern int func_ov007_021b4c84(Ov007_021b8e90 *self);

extern int func_ov007_021b5b90(Ov007_021b8ecc *game);

#endif /* GAME_OV007_SHARED_H_ */
