#include "game/main_shared.h"
#include "game/sprite_list.h"
#include <nnsys/fnd_heap.h>

extern SpriteQueue *data_02093e24;
extern SpriteQueue *data_02093e28;

extern void func_02007564(void *block, int group);
extern void func_020063b0(int engine);

void func_02006308(int engines) {
    SpriteQueue *queue;

    if (engines & 1) {
        queue = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(SpriteQueue), 4);
        if (queue != 0) {
            func_02007564(queue, 1);
        }
        data_02093e24 = queue;
        func_020063b0(1);
    }
    if (engines & 2) {
        queue = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(SpriteQueue), 4);
        if (queue != 0) {
            func_02007564(queue, 1);
        }
        data_02093e28 = queue;
        func_020063b0(2);
    }
}
