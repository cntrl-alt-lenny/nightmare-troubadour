#include "../game/cell_animation.h"

int CellAnimation_IsPlaying(CellAnimation *sprite) {
    return sprite->control.active;
}
