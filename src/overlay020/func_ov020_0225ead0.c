typedef struct {
    int unk0;
    int unk4;
    char pad8[0x24];
    int unk2c;
} Dialog;

extern void Touch_GetPoint(int *x, int *y);
extern void Touch_GetStartPoint(int *x, int *y);
extern int func_ov020_0225ed84(Dialog *dialog);

int func_ov020_0225ead0(Dialog *dialog, int arg1) {
    int x, y;
    int height, top;

    if (arg1) {
        Touch_GetPoint(&x, &y);
    } else {
        Touch_GetStartPoint(&x, &y);
    }
    height = dialog->unk2c * 8;
    top = func_ov020_0225ed84(dialog);
    if (dialog->unk4 < 0) {
        return (x >= 0x18 && x < 0xe8) && (y >= top + 6 && y < top + height - 4);
    }
    if (dialog->unk4 == 0xb) {
        return x >= 0x10 && x < 0xf0;
    }
    return (x >= 0x10 && x < 0xf0) && (y >= top && y < top + height);
}
