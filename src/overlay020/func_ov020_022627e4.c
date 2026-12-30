typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    int active;
    int unk4;
    int unk8;
    int x;
    int y;
} Ov020DialogButton;

void func_ov020_022627e4(Ov020Point *out, Ov020DialogButton *button) {
    Ov020Point centre;
    int width = button->unk8 < 14 ? 0x30 : 0x20;

    centre.x = button->x * 8 + width / 2;
    centre.y = button->y * 8 + 16;
    *out = centre;
}
