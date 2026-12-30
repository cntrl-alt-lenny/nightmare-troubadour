typedef struct Point {
    int x;
    int y;
} Point;

typedef struct Dialog {
    int unk0;
    int mode;
    char pad8[0x20];
    int row;
} Dialog;

extern int func_ov020_021b9e2c(void);

void func_ov020_0225cc10(Point *out, Dialog *dialog, int index) {
    Point point;

    switch (dialog->mode) {
    case 5:
        point.x = ((index % 10) << 4) + 56;
        point.y = (dialog->row << 3) + ((index / 10) << 4) + 8;
        break;
    case 6:
    case 9:
    default:
        if (dialog->mode < 0) {
            point.x = 144 - ((func_ov020_021b9e2c() > 6 ? 6 : func_ov020_021b9e2c()) * 32) / 2 + index * 32;
            point.y = 74;
        } else {
            point.x = index * 24 + 64;
            point.y = dialog->row * 8 + 8;
        }
        break;
    }
    *out = point;
}
