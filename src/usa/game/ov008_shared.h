/* Records of overlay 8 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV008_SHARED_H_
#define GAME_OV008_SHARED_H_

#include "game/types.h"
#include "../game/script_player.h"

typedef struct Ov008_021b6980 {
    Script *script;
    int state;
    int timer;
    int unkc;
    int unk10;
    int unk14;
} Ov008_021b6980;                   /* 0x18 bytes */

extern Ov008_021b6980 data_ov008_021b5254;
extern int func_ov008_021b4be8(Ov008_021b6980 *self);

extern int func_ov008_021b4c30(Ov008_021b6980 *self);

extern int func_ov008_021b4adc(Ov008_021b6980 *arg0);

extern int func_ov008_021b48f8(Ov008_021b6980 *arg0);

extern int func_ov008_021b4890(Ov008_021b6980 *arg0, int show);


extern int func_ov008_021b49e0(Ov008_021b6980 *arg0);

#endif /* GAME_OV008_SHARED_H_ */
