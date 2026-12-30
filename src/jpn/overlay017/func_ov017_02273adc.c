#include "../game/angle_tables.h"
#include "../game/scene2d.h"

typedef unsigned short u16;

extern int data_ov017_02275260;
extern int data_ov017_02275128;
extern void func_ov017_02273cd0(int *r, int *g, int *b, int angle, int s, int v);

#define RGB(r, g, b) \
    ((((r) * 31 / 255 >> 12) & 0x1f) | ((u16)((((b) * 31 / 255 >> 12) & 0x1f) << 10) | (((g) * 31 / 255 >> 12) & 0x1f) << 5))

void func_ov017_02273adc(void) {
    int r = 0x93000;
    int g = 0x98000;
    int b = 0xd3000;

    data_ov017_02275128 = (gSinCosTable[(data_ov017_02275260 >> 4) * 2] * 0x3e >> 12) + 0xed;
    data_ov017_02275260 += 0xc0;
    data_ov017_02275128 <<= 12;
    func_ov017_02273cd0(&r, &g, &b, data_ov017_02275128, 0x4da, 0xd3d);
    data_ov017_02275260 %= 0xffff;
    BG_PALETTE(0)[0] = RGB(r, g, b);
    DB_BG_PALETTE(0)[0] = RGB(r, g, b);
}
