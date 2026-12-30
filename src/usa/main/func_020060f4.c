#include <nitro/mi.h>

typedef struct SpriteQueue SpriteQueue;
extern SpriteQueue *data_02092564;
extern SpriteQueue *data_02092568;

void func_020060f4(int engine) {
    SpriteQueue *queue;

    switch (engine) {
    case 1:
        queue = data_02092564;
        break;
    case 2:
        queue = data_02092568;
        break;
    default:
        queue = 0;
        break;
    }
    MI_CpuFillFast(queue, 0xc0, 0x400);
}
