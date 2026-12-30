typedef struct {
    int active;
    int unk4;
    int unk8;
    int x;
    int y;
} Ov020DialogButton;

int func_ov020_02262988(Ov020DialogButton *button, int x, int y) {
    int width;
    int left;
    int top;

    if (button->active == 0) {
        return 0;
    }
    width = button->unk8 < 14 ? 0x30 : 0x20;
    left = button->x * 8;
    if (x >= left && x < width + left) {
        top = button->y * 8;
        if (y >= top && y < top + 0x20) {
            return 1;
        }
    }
    return 0;
}
