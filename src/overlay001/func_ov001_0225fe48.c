typedef unsigned short u16;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov001_0225fe48(void *arg0, CellAnimation *sprite, int firstFrame, int value, int x, unsigned int y, int width, int digits, int showZeros, int arg9, int arg10) {
    Vec2 pos;
    u16 frame;

    x += (width * (digits - 1)) << 12;
    if (value != 0) {
        while ((value | showZeros) != 0 && digits-- != 0) {
            frame = firstFrame + value % 10;
            value /= 10;
            pos.x = x;
            pos.y = y;
            G2d_ApplyCellFrame(sprite, frame);
            func_0201c010(arg0, sprite->unk2c, &pos, 0, 0, 0, 0, 1, arg9, arg10, 0, 0);
            x -= width << 12;
        }
    } else {
        while (digits-- != 0) {
            pos.x = x;
            pos.y = y;
            frame = firstFrame;
            G2d_ApplyCellFrame(sprite, frame);
            /* The original passes 2 here, not arg0. */
            func_0201c010((void *)2, sprite->unk2c, &pos, 0, 0, 0, 0, 1, arg9, arg10, 0, 0);
            x -= width << 12;
            if (showZeros == 0) {
                return;
            }
        }
    }
}
