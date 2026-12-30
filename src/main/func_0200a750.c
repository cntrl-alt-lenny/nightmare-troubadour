typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 1;
    u32 unk0_2 : 1;
    u32 unk0_3 : 1;
    u32 unk0_4 : 1;
    u32 unk0_5 : 1;
    u32 unk0_6 : 16;
    u32 unk0_22 : 1;
    u32 unk0_23 : 9;
} StateFlags;

typedef struct {
    short unk0;
    short unk2;
} StateValue;

typedef struct {
    StateFlags flags;
    StateValue values[5];
} MatrixState;

typedef struct {
    u32 count;
} MatrixTracks;

typedef struct {
    char pad0[0x8c];
    MatrixTracks *unk8c;
    MatrixState unk90[1];
} Object3d;

int func_0200a750(Object3d *object, u32 mode, u32 val, int flag) {
    if (object != 0 && object->unk8c != 0) {
        u32 i;
        u32 count = object->unk8c->count;

        for (i = 0; i < count; i++) {
            MatrixState *e = &object->unk90[i];

            e->flags.unk0_0 = 1;
            if (flag >= 0) {
                e->flags.unk0_5 = flag;
            }
            switch (mode) {
            case 0:
                val = 0;
            case 6: {
                int j;

                for (j = 0; j < 5; j++) {
                    e->values[j].unk0 = val;
                    e->values[j].unk2 = 0;
                }
                e->flags.unk0_6 = val;
            }
            case 5:
                e->flags.unk0_1 = 0;
                e->flags.unk0_2 = 0;
                e->flags.unk0_3 = 0;
                e->flags.unk0_4 = 0;
                break;
            case 7:
                e->flags.unk0_22 = 0;
                break;
            case 1:
                e->flags.unk0_1 = 1;
                e->flags.unk0_2 = 0;
                e->flags.unk0_4 = 0;
                break;
            case 2:
                e->flags.unk0_2 = 1;
                e->flags.unk0_1 = 0;
                e->flags.unk0_3 = 0;
                break;
            case 3:
                e->flags.unk0_3 = 1;
                e->flags.unk0_2 = 0;
                break;
            case 4:
                e->flags.unk0_4 = 1;
                e->flags.unk0_1 = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}
