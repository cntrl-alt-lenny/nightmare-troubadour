#include <nitro/mi.h>

#include "../game/sprite_list.h"

void func_020060c4(int engine) {
    SpriteQueue *queue;

    switch (engine) {
    case 1:
        queue = data_02092504;
        break;
    case 2:
        queue = data_02092508;
        break;
    default:
        queue = 0;
        break;
    }
    MI_CpuFillFast(queue, 0xc0, 0x400);
}
