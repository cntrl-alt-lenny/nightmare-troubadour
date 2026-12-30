typedef short s16;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} UnkRange;

typedef struct {
    char pad0[0xa348];
    int unka348;
} UnkOv001;

extern UnkOv001 data_ov001_022631e8;
extern void func_ov001_02261428(int *a, int b, int c, UnkRange *d, void *size);

void func_ov001_02260390(int unused0, int unused1, int value, int x, int y, int width, int digits, int pad) {
    UnkOv001 *work = &data_ov001_022631e8;
    UnkRange range;

    x += width * (digits - 1);
    if (value != 0) {
        while ((value | pad) != 0 && digits-- != 0) {
            range.unk0 = 0;
            range.unk4 = 5;
            range.unk2 = value % 10 * 8;
            range.unk6 = value % 10 * 8 + 8;
            value /= 10;
            func_ov001_02261428(&work->unka348, x, y, &range, 0);
            x -= width;
        }
    } else {
        while (digits-- != 0) {
            range.unk0 = 0;
            range.unk4 = 5;
            range.unk2 = 0;
            range.unk6 = 8;
            func_ov001_02261428(&work->unka348, x, y, &range, 0);
            x -= width;
            if (pad == 0) {
                return;
            }
        }
    }
}
