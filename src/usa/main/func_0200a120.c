#include "../game/object3d.h"
typedef unsigned short u16;
typedef unsigned int u32;

int func_0200a120(Object3d *o, u32 mode, int val, int flag) {
    if (o != 0 && o->textureTracks != 0) {
        u32 i;
        int j;
        u32 count = o->textureTracks->count;
        TextureTrack *g;
        FrameState *e;

        for (i = 0; i < count; i++) {
            g = o->textureTracks->tracks[i];
            e = &o->textureStates[i];
            e->flags.on = 1;
            if (flag >= 0) {
                e->flags.loop = flag;
            }
            switch (mode) {
            case 0:
                val = 0;
            case 6:
                e->pos.index = 0;
                for (j = 0; j < g->curve.count; j++) {
                    FramePosition *pos = &e->pos;

                    if (g->curve.starts[j] > val) {
                        break;
                    }
                    pos->index++;
                }
                e->pos.previous = 0;
                e->pos.tick = val;
            case 5:
                e->flags.forward = 0;
                e->flags.backward = 0;
                e->flags.stepForward = 0;
                e->flags.stepBackward = 0;
                break;
            case 7:
                e->flags.done = 0;
                break;
            case 1:
                e->flags.forward = 1;
                e->flags.backward = 0;
                e->flags.stepBackward = 0;
                break;
            case 2:
                e->flags.backward = 1;
                e->flags.forward = 0;
                e->flags.stepForward = 0;
                break;
            case 3:
                e->flags.stepForward = 1;
                e->flags.backward = 0;
                break;
            case 4:
                e->flags.stepBackward = 1;
                e->flags.forward = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}
