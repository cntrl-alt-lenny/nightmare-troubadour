#include "../game/sprite_list.h"
#include <nitro/os_cache.h>
#include <nitro/mi.h>

extern void func_020484c8(const void *start, unsigned int size);
typedef unsigned short u16;
typedef unsigned int u32;



void SpriteList_Send(int engine) {
    SpriteQueue *queue;
    int count;
    int order;
    int index;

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
    count = 0;
    for (order = 0; order < 0x20; order++) {
        index = queue->first[order];
        while (index != -1) {
            MIi_CpuCopy16(&queue->entries[index].sprite, &queue->output[count++], 6);
            index = queue->entries[index].next;
        }
    }
    func_020484c8(queue, sizeof(queue->output));
    queue->send(queue, 0, sizeof(queue->output));
}
