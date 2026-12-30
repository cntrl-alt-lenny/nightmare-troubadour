typedef short s16;
typedef int s32;

typedef struct {
    char pad0[0x12c];
    s16 angleX;
    s16 angleY;
    s16 angleZ;
    char pad132[0xe];
    s32 mode : 4;
    s32 unk140_4 : 28;
} Ov000Work;

extern Ov000Work data_ov000_0225a6fc;

void func_ov000_021b8668(int x, int y, int z) {
    Ov000Work *work = &data_ov000_0225a6fc;

    switch (work->mode) {
    case 1:
    case 2:
    case 4:
        work->angleX = -x;
        work->angleY = -y;
        work->angleZ = z;
        return;
    }
    work->angleX = x;
    work->angleY = y;
    work->angleZ = z;
}
