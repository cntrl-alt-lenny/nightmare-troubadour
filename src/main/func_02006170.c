#include "game/sprite_list.h"

void func_02006170(int index, int order, int engine) {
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
    queue->entries[index].next = queue->first[order];
    queue->first[order] = index;
}
