#include "../game/object3d.h"
typedef unsigned int u32;

int func_0200a7a0(Object3d *object, int mode, u32 val, int flag) {
    if (object != 0 && object->nodeAnimation != 0) {
        NodeState *flags = &object->nodeState;

        flags->on = 1;
        flags->loop = flag;
        switch (mode) {
        case 0:
            val = 0;
        case 6:
            flags->frame = val;
        case 5:
            flags->forward = 0;
            flags->backward = 0;
            flags->stepForward = 0;
            flags->stepBackward = 0;
            break;
        case 1:
            flags->forward = 1;
            flags->backward = 0;
            flags->stepBackward = 0;
            break;
        case 2:
            flags->backward = 1;
            flags->forward = 0;
            flags->stepForward = 0;
            break;
        case 3:
            flags->stepForward = 1;
            flags->backward = 0;
            break;
        case 4:
            flags->stepBackward = 1;
            flags->forward = 0;
            break;
        }
        return 1;
    }
    return 0;
}
