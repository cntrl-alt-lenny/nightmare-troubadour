typedef short s16;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} UnkRange;

extern void func_ov001_02261428(int *a, int b, int c, UnkRange *d, void *size);

void func_ov001_022613e8(int *a, int b, int c) {
    UnkRange range;

    range.unk0 = range.unk2 = 0;
    range.unk4 = range.unk6 = *a;
    func_ov001_02261428(a, b, c, &range, 0);
}
