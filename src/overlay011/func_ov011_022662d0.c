#include "game/ov000_core.h"

extern Ov000Button data_ov011_0227b3cc;
extern int func_ov000_021b6458(Ov000Button *self);

char *func_ov011_022662d0(void) {
    return (char *)func_ov000_021b6458(&data_ov011_0227b3cc);
}
