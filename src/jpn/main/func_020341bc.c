#include "game/sprite_palette.h"

void func_020341bc(SpritePaletteLocation *proxy) {
    int i;

    for (i = 0; i < 3; i++) {
        proxy->location[i] = -1;
    }
}
