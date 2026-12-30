typedef struct {
    char pad0[4];
    unsigned short frameCount;
} AnimationData;

typedef struct {
    int unk0;
    char pad4[4];
    AnimationData *unk8;
} Animation;

typedef struct {
    Animation *unk0;
    unsigned int unk4_0 : 1;
    unsigned int unk4_1 : 2;
    unsigned int unk4_3 : 1;
    int unk8;
} Unk021b8cec;

void func_ov000_021b8cec(Unk021b8cec *obj) {
    Animation *animation = obj->unk0;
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
