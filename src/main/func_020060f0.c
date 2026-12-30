#include "game/sprite_list.h"
typedef unsigned short u16;


extern void func_02006170(int index, int order, int engine);

Sprite *func_020060f0(int engine, int order) {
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
    if (queue->count < 128) {
        func_02006170(queue->count, order, engine);
        return &queue->entries[queue->count++].sprite;
    }
    return 0;
}
