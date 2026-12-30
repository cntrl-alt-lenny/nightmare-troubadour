#include "../game/angle_tables.h"
#include "../game/scene2d.h"

typedef unsigned short u16;

extern int data_ov022_0227cb80;
extern int data_ov022_0227c800;

extern void func_ov000_021bfd9c(int *red, int *green, int *blue, int arg3, int arg4, int arg5);

void func_ov022_022747f4(void) {
    int red = 0x93000;
    int green = 0x98000;
    int blue = 0xd3000;

    data_ov022_0227c800 = (gSinCosTable[(data_ov022_0227cb80 >> 4) * 2] * 0x3e >> 12) + 0xed;
    data_ov022_0227cb80 += 0xc0;
    data_ov022_0227c800 <<= 12;
    func_ov000_021bfd9c(&red, &green, &blue, data_ov022_0227c800, 0x4da, 0xd3d);
    data_ov022_0227cb80 %= 0xffff;
    DB_BG_PALETTE(0)[0] = (((red * 31 / 255) >> 12) & 0x1f) | ((u16)((((blue * 31 / 255) >> 12) & 0x1f) << 10) | (((green * 31 / 255) >> 12) & 0x1f) << 5);
    BG_PALETTE(0)[0] = DB_BG_PALETTE(0)[0];
}
