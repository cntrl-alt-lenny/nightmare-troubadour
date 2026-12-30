/* Records of overlay 9 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV009_SHARED_H_
#define GAME_OV009_SHARED_H_

#include "types.h"
#include "game/script_player.h"

/* data_ov009_021b6954 */
typedef struct Ov009_021b6954 {
    Script *script;
    int state;
    int timer;
    int unkC;
    int unk10;
} Ov009_021b6954;                   /* 0x14 bytes */

extern Ov009_021b6954 data_ov009_021b6954;

extern int func_ov009_021b6880(Ov009_021b6954 *arg0);

extern int func_ov009_021b679c(Ov009_021b6954 *holder);

extern int func_ov009_021b675c(Ov009_021b6954 *holder);

extern int func_ov009_021b66ac(Ov009_021b6954 *self);

#endif /* GAME_OV009_SHARED_H_ */
