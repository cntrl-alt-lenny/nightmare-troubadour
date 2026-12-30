typedef struct {
    char pad0[0xe8c];
    int unke8c;
} UnkOv001Sub;

typedef struct {
    char pad0[0xa374];
    int unka374;
} UnkOv001;

extern UnkOv001Sub data_ov001_022661e8;
extern UnkOv001 data_ov001_022631e8;
extern unsigned int Touch_IsPressed(void);
extern unsigned int Touch_IsHeld(void);
extern void Touch_GetPoint(int *x, int *y);

int func_ov001_02260828(int allowHeld) {
    UnkOv001 *work = &data_ov001_022631e8;
    int x;
    int y;
    int row;

    if (data_ov001_022661e8.unke8c != 0) {
        return 0;
    }
    if (work->unka374 != 1 && work->unka374 != 2) {
        return 0;
    }
    if (Touch_IsPressed() || (allowHeld && Touch_IsHeld())) {
        Touch_GetPoint(&x, &y);
        if (x > 0x20 && x < 0xe0 && y > 0x1f && y < 0x97) {
            row = (y - 0x1f) / 20;
            if (row >= 5) {
                row = 5;
            }
            return row + 1;
        }
    }
    return 0;
}
