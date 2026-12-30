#include "../game/object3d.h"
typedef unsigned int u32;

int func_0200a5c8(Object3d *object, u32 mode, u32 val, int flag) {
    if (object != 0 && object->matrixTracks != 0) {
        u32 i;
        u32 count = object->matrixTracks->count;

        for (i = 0; i < count; i++) {
            MatrixState *e = &object->matrixStates[i];

            e->flags.on = 1;
            if (flag >= 0) {
                e->flags.loop = flag;
            }
            switch (mode) {
            case 0:
                val = 0;
            case 6: {
                int j;

                for (j = 0; j < 5; j++) {
                    e->values[j].tick = val;
                    e->values[j].index = 0;
                }
                e->flags.frame = val;
            }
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
