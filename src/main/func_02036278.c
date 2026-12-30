#include "game/sprite_palette.h"

void func_02036278(SpritePaletteLocation *proxy) {
    int i;

    for (i = 0; i < 3; i++) {
        proxy->location[i] = -1;
    }
}
