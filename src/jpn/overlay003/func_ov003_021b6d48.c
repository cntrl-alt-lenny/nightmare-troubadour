#include "../game/scene2d.h"

typedef unsigned short u16;

int func_ov003_021b6d48(void *unused) {
    DB_BG_PALETTE(0)[0] = 0;
    BG_PALETTE(0)[0] = DB_BG_PALETTE(0)[0];
    return 1;
}
