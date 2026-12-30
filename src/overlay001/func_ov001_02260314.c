typedef short s16;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} UnkRange;

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkSize;

typedef struct {
    char pad0[0xa348];
    int unka348;
} UnkOv001;

extern UnkOv001 data_ov001_022631e8;
extern void func_ov001_02261428(int *a, int b, int c, UnkRange *d, UnkSize *size);

void func_ov001_02260314(int unused, int row, int x, int y, int width) {
    UnkOv001 *work = &data_ov001_022631e8;
    UnkRange range;
    UnkSize size;

    if (width == 0) {
        return;
    }
    range.unk0 = 8;
    range.unk4 = 16;
    range.unk2 = row * 8;
    range.unk6 = row * 8 + 8;
    size.unk0 = width;
    size.unk2 = 8;
    func_ov001_02261428(&work->unka348, x, y, &range, &size);
}
