#include <nitro/io.h>
/* The depth register takes bits 9 to 23. */

#include "../game/display_load.h"

void G3X_SetOneDotDepth(int arg) {
    REG_1DOT_DEPTH = (arg >> 9) & 0x7fff;
}
