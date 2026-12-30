#include "game/ov000_story.h"
#include "game/ov021_shared.h"

extern Ov021SceneState data_ov021_022622e0;

Point func_ov021_02260f40(int arg0) {
    Point pos;
    int scroll = data_ov021_022622e0.unk80;
    int row = (((scroll & 0x40) >> 6) ^ 1) ^ (arg0 & 1);

    pos.x = -(scroll & 0x3f) / 2 + arg0 * 32;
    pos.y = row * 27 + 0x71 - (data_ov021_022622e0.unk88 - 0x100);
    return pos;
}
