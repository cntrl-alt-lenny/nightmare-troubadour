/* Records of overlay 8 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV008_SHARED_H_
#define GAME_OV008_SHARED_H_

#include "types.h"
#include "game/script_player.h"

typedef struct Ov008_021b6980 {
    Script *script;
    int state;
    int timer;
    int unkc;
    int unk10;
    int unk14;
} Ov008_021b6980;                   /* 0x18 bytes */

extern Ov008_021b6980 data_ov008_021b6f70;
extern int func_ov008_021b6b60(Ov008_021b6980 *holder);
extern int func_ov008_021b6cf4(Ov008_021b6980 *self);

extern int func_ov008_021b68e8(Ov008_021b6980 *arg0);
extern int func_ov008_021b6d3c(Ov008_021b6980 *self);

extern int func_ov008_021b6be8(Ov008_021b6980 *arg0);

extern int func_ov008_021b69e8(Ov008_021b6980 *arg0);

extern int func_ov008_021b6980(Ov008_021b6980 *arg0, int show);

extern int func_ov008_021b670c(Ov008_021b6980 *unusedState);

extern int func_ov008_021b6ad0(Ov008_021b6980 *arg0);

#endif /* GAME_OV008_SHARED_H_ */
