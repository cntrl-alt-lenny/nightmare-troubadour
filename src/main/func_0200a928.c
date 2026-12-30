typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 1;
    u32 unk0_2 : 1;
    u32 unk0_3 : 1;
    u32 unk0_4 : 1;
    u32 unk0_5 : 1;
    u32 unk0_6 : 16;
    u32 unk0_22 : 10;
} StateFlags;

typedef struct {
    char pad0[0x84];
    void *unk84;
    StateFlags unk88;
} Object3d;

int func_0200a928(Object3d *object, int mode, u32 val, int flag) {
    if (object != 0 && object->unk84 != 0) {
        StateFlags *flags = &object->unk88;

        flags->unk0_0 = 1;
        flags->unk0_5 = flag;
        switch (mode) {
        case 0:
            val = 0;
        case 6:
            flags->unk0_6 = val;
        case 5:
            flags->unk0_1 = 0;
            flags->unk0_2 = 0;
            flags->unk0_3 = 0;
            flags->unk0_4 = 0;
            break;
        case 1:
            flags->unk0_1 = 1;
            flags->unk0_2 = 0;
            flags->unk0_4 = 0;
            break;
        case 2:
            flags->unk0_2 = 1;
            flags->unk0_1 = 0;
            flags->unk0_3 = 0;
            break;
        case 3:
            flags->unk0_3 = 1;
            flags->unk0_2 = 0;
            break;
        case 4:
            flags->unk0_4 = 1;
            flags->unk0_1 = 0;
            break;
        }
        return 1;
    }
    return 0;
}
