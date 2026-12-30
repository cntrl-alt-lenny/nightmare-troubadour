/* Records of overlay 7 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV007_SHARED_H_
#define GAME_OV007_SHARED_H_

#include "types.h"

/* data_ov007_021b8e90 */
typedef struct Ov007_021b8e90 {
    int unk0;
    int unk4;
    int unk8;
    u8 padC[0x24];
} Ov007_021b8e90;                   /* 0x30 bytes */

/* data_ov007_021b8ecc */
typedef struct Ov007_021b8ecc {
    u8 pad0[0x18];
    int unk18;
} Ov007_021b8ecc;                   /* 0x1c bytes */

extern Ov007_021b8e90 data_ov007_021b8e90;
extern Ov007_021b8ecc data_ov007_021b8ecc;

#endif /* GAME_OV007_SHARED_H_ */
