#include "../game/sprite_list.h"

extern void func_020060c4(int engine);

void SpriteList_Clear(int engine) {
    SpriteQueue *queue;
    int order;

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
    for (order = 0; order < 0x20; order++) {
        queue->first[order] = -1;
    }
    queue->count = 0;
    func_020060c4(engine);
}
