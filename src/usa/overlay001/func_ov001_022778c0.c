#include "../game/angle_tables.h"
#include "../game/scene2d.h"

typedef unsigned short u16;

extern int data_ov001_0227a020;
extern int data_ov001_02279c80;
extern void func_ov001_02277ab4(int *r, int *g, int *b, int angle, int s, int v);

#define RGB(r, g, b) \
    ((((r) * 31 / 255 >> 12) & 0x1f) | ((u16)((((b) * 31 / 255 >> 12) & 0x1f) << 10) | (((g) * 31 / 255 >> 12) & 0x1f) << 5))

void func_ov001_022778c0(void) {
    int r = 0x93000;
    int g = 0x98000;
    int b = 0xd3000;

    data_ov001_02279c80 = (gSinCosTable[(data_ov001_0227a020 >> 4) * 2] * 0x3e >> 12) + 0xed;
    data_ov001_0227a020 += 0xc0;
    data_ov001_02279c80 <<= 12;
    func_ov001_02277ab4(&r, &g, &b, data_ov001_02279c80, 0x4da, 0xd3d);
    data_ov001_0227a020 %= 0xffff;
    BG_PALETTE(0)[0] = RGB(r, g, b);
    DB_BG_PALETTE(0)[0] = RGB(r, g, b);
}
