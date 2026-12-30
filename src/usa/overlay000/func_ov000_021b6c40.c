#include "../game/ov000_shared.h"

void func_ov000_021b6c40(Ov000Unk *obj) {
    G3dAnmObj *animation = obj->unk0;
    unsigned int state = obj->unk4_1;

    switch (state) {
    case 0:
        break;
    case 1:
        switch (obj->unk4_3) {
        case 0: {
            int end;

            animation->unk00 += obj->unk8;
            end = animation->data->frameCount << 12;
            if (animation->unk00 >= end) {
                switch (obj->unk4_0) {
                case 0:
                    animation->unk00 = end - 0x1000;
                    state = 2;
                    break;
                case 1:
                    animation->unk00 = 0;
                    break;
                }
            }
            break;
        }
        case 1:
            animation->unk00 -= obj->unk8;
            if (animation->unk00 <= 0) {
                switch (obj->unk4_0) {
                case 0:
                    animation->unk00 = 0;
                    state = 2;
                    break;
                case 1:
                    animation->unk00 = (animation->data->frameCount << 12) - 0x1000;
                    break;
                }
            }
            break;
        }
        break;
    case 2:
        break;
    }
    obj->unk4_1 = state;
}
