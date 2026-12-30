#include "game/sprite_palette.h"

void func_020341fc(SpritePaletteLocation *proxy) {
    int i;

    for (i = 0; i < 3; i++) {
        proxy->location[i] = -1;
    }
}
