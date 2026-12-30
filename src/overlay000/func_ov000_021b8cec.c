#include "game/ov000_shared.h"

void func_ov000_021b8cec(Ov000Unk *obj) {
    Ov000Animation *animation = obj->unk0;
    unsigned int state = obj->unk4_1;

    switch (state) {
    case 0:
        break;
    case 1:
        switch (obj->unk4_3) {
        case 0: {
            int end;

            animation->unk0 += obj->unk8;
            end = animation->unk8->frameCount << 12;
            if (animation->unk0 >= end) {
                switch (obj->unk4_0) {
                case 0:
                    animation->unk0 = end - 0x1000;
                    state = 2;
                    break;
                case 1:
                    animation->unk0 = 0;
                    break;
                }
            }
            break;
        }
        case 1:
            animation->unk0 -= obj->unk8;
            if (animation->unk0 <= 0) {
                switch (obj->unk4_0) {
                case 0:
                    animation->unk0 = 0;
                    state = 2;
                    break;
                case 1:
                    animation->unk0 = (animation->unk8->frameCount << 12) - 0x1000;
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
