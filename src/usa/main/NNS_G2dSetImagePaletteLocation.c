#include "../game/cell_animation.h"

void NNS_G2dSetImagePaletteLocation(SpritePaletteLocation *palette, int engine, int offset) {
    palette->location[engine] = offset;
}
