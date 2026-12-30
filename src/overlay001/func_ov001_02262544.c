typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 31;
} UnkSprite;

typedef struct {
    char pad0[0x188];
    UnkSprite unk188;
    char pad18c[0xbd00];
    int unkbe8c;
    char padbe90[8];
    u32 unkbe98;
} UnkOv001;

typedef struct {
    char pad0[0x370];
    int unk370;
} UnkOv001Sub;

extern UnkOv001Sub data_ov001_0226d1e8;
extern UnkOv001 data_ov001_022631e8;
extern void func_ov000_021b6ccc(void *list, int b, int c, int d, int e, int f, int g, u32 h, int i);

void func_ov001_02262544(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    int index = data_ov001_0226d1e8.unk370 - 1;
    u32 count;

    work->unkbe98 = index == 0 ? 0xf : 0x1e;
    count = work->unkbe98;
    if (count > 6) {
        func_ov000_021b6ccc(&work->unk188, 0xf0, 0x10, 0x10, 0x8e, 0xc, 0x18, count, 6);
    } else {
        work->unk188.unk0_0 = 0;
    }
    work->unkbe8c = -1;
}
