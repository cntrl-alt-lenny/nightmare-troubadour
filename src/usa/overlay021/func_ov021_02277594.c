#include "../game/ov000_story.h"
#include "../game/ov021_shared.h"

Point func_ov021_02277594(int arg0) {
    Ov021SceneState *work = &data_ov021_022792e0;
    Point pos;

    switch (arg0) {
    case 0:
        pos.x = 0x44;
        pos.y = 0x38;
        break;
    default:
        pos.x = 0xbc;
        pos.y = 0x50;
        break;
    }
    if (work->unk58 < 0) {
        pos.y += 0x38;
    }
    return pos;
}
