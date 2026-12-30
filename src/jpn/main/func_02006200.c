#include "../game/main_shared.h"
#include "../game/sprite_list.h"
#include <nnsys/fnd_heap.h>


extern void func_02007458(void *block, int group);
extern void func_020062a8(int engine);

void func_02006200(int engines) {
    SpriteQueue *queue;

    if (engines & 1) {
        queue = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, sizeof(SpriteQueue), 4);
        if (queue != 0) {
            func_02007458(queue, 1);
        }
        data_02092504 = queue;
        func_020062a8(1);
    }
    if (engines & 2) {
        queue = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, sizeof(SpriteQueue), 4);
        if (queue != 0) {
            func_02007458(queue, 1);
        }
        data_02092508 = queue;
        func_020062a8(2);
    }
}
