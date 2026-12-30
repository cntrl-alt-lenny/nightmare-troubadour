/* Records of overlay 7 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV007_SHARED_H_
#define GAME_OV007_SHARED_H_

#include "types.h"

/* data_ov007_021b8e90 */
typedef struct Ov007_021b8e90 {
    struct Script *script;
    int state, timer, unkC;
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
} Ov007_021b8e90;                   /* 0x30 bytes */

/* data_ov007_021b8ecc */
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

extern Ov007_021b8e90 data_ov007_021b8e90;
extern Ov007_021b8ecc data_ov007_021b8ecc;
extern int func_ov007_021b6768(void *arg0, int row, int line);
extern int func_ov007_021b692c(Ov007_021b8e90 *arg0, int show);
extern int func_ov007_021b6994(Ov007_021b8e90 *holder);
extern int func_ov007_021b6ba8(Ov007_021b8e90 *holder);
extern int func_ov007_021b6c58(Ov007_021b8e90 *holder);
extern int func_ov007_021b6cf4(Ov007_021b8e90 *self);
extern int func_ov007_021b6d98(Ov007_021b8ecc *arg0);
extern int func_ov007_021b6e48(Ov007_021b8ecc *arg0);
extern int func_ov007_021b6fdc(Ov007_021b8ecc *arg0, int show);
extern int func_ov007_021b7040(Ov007_021b8ecc *self);
extern int func_ov007_021b7070(Ov007_021b8ecc *self);
extern int func_ov007_021b7124(Ov007_021b8ecc *self);
extern int func_ov007_021b71b8(Ov007_021b8ecc *arg0);
extern int func_ov007_021b7204(Ov007_021b8ecc *self);
extern int func_ov007_021b7560(Ov007_021b8ecc *arg0);
extern int func_ov007_021b7860(Ov007_021b8ecc *self);
extern int func_ov007_021b7b78(Ov007_021b8ecc *self);
extern int func_ov007_021b7c38(Ov007_021b8ecc *self);

extern int func_ov007_021b6868(Ov007_021b8e90 *arg0);
extern int func_ov007_021b6f04(Ov007_021b8ecc *arg0);

extern int func_ov007_021b6c50(Ov007_021b8e90 *unusedState);

extern int func_ov007_021b7b70(Ov007_021b8ecc *unusedState);

extern int func_ov007_021b6d3c(Ov007_021b8e90 *self);

extern int func_ov007_021b7c70(Ov007_021b8ecc *game);

#endif /* GAME_OV007_SHARED_H_ */
