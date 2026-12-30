#include "../game/main_shared.h"
#include "../game/sprite_list.h"
#include <nnsys/fnd_heap.h>


extern void func_02007488(void *block, int group);
extern void func_020062d8(int engine);

void func_02006230(int engines) {
    SpriteQueue *queue;

    if (engines & 1) {
        queue = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, sizeof(SpriteQueue), 4);
        if (queue != 0) {
            func_02007488(queue, 1);
        }
        data_02092564 = queue;
        func_020062d8(1);
    }
    if (engines & 2) {
        queue = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, sizeof(SpriteQueue), 4);
        if (queue != 0) {
            func_02007488(queue, 1);
        }
        data_02092568 = queue;
        func_020062d8(2);
    }
}
