typedef unsigned short u16;

#define DB_BG_PALETTE ((u16 *)0x05000400)
#define BG_PALETTE ((u16 *)0x05000000)

extern int data_ov019_0225ff20;
extern int data_ov019_0225fdc0;
extern const short gSinCosTable[];

extern void func_ov000_021c1f2c(int *red, int *green, int *blue, int arg3, int arg4, int arg5);

void func_ov019_0225f770(void) {
    int red = 0x93000;
    int green = 0x98000;
    int blue = 0xd3000;

    data_ov019_0225fdc0 = (gSinCosTable[(data_ov019_0225ff20 >> 4) * 2] * 0x3e >> 12) + 0xed;
    data_ov019_0225ff20 += 0xc0;
    data_ov019_0225fdc0 <<= 12;
    func_ov000_021c1f2c(&red, &green, &blue, data_ov019_0225fdc0, 0x4da, 0xd3d);
    data_ov019_0225ff20 %= 0xffff;
    DB_BG_PALETTE[0] = (((red * 31 / 255) >> 12) & 0x1f) | ((u16)((((blue * 31 / 255) >> 12) & 0x1f) << 10) | (((green * 31 / 255) >> 12) & 0x1f) << 5);
    BG_PALETTE[0] = DB_BG_PALETTE[0];
}
