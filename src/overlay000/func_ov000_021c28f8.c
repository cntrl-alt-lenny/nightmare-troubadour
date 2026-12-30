#include "game/ov000_story.h"

typedef unsigned int u32;

extern void Ov000_MovePortrait(Portrait *portrait, int x, int y, int frames);

int func_ov000_021c28f8(int *args) {
    Ov000_MovePortrait(&data_ov000_0225d094[args[1]], args[2] << 12, args[3] << 12, args[4]);
    return 1;
}
