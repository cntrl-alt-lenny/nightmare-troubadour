#include "game/memory_clear.h"

typedef struct SpriteQueue SpriteQueue;
extern SpriteQueue *data_02093e24;
extern SpriteQueue *data_02093e28;

void func_020061cc(int engine) {
    SpriteQueue *queue;

    switch (engine) {
    case 1:
        queue = data_02093e24;
        break;
    case 2:
        queue = data_02093e28;
        break;
    default:
        queue = 0;
        break;
    }
    MI_CpuFillFast(queue, 0xc0, 0x400);
}
