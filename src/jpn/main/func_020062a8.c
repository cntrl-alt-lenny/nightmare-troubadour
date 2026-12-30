#include "../game/sprite_list.h"
#include <nitro/mi.h>
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;


extern void SpriteList_Clear(int engine);
extern void GXS_LoadOAM(const void *src, unsigned int offset, unsigned int size);
extern void GX_LoadOAM(const void *src, unsigned int offset, unsigned int size);

void func_020062a8(int engine) {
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
    MI_CpuClear16(queue, sizeof(*queue));
    SpriteList_Clear(engine);
    queue->engine = engine;
    switch (engine) {
    case 1:
        queue->send = GX_LoadOAM;
        return;
    case 2:
        queue->send = GXS_LoadOAM;
        return;
    }
}
