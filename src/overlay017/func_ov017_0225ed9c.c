typedef unsigned short u16;

#define BG_PALETTE ((u16 *)0x05000000)
#define DB_BG_PALETTE ((u16 *)0x05000400)

extern int data_ov017_02260700;
extern const short gSinCosTable[];
extern int data_ov017_02260508;
extern void func_ov017_0225ef90(int *r, int *g, int *b, int angle, int s, int v);

#define RGB(r, g, b) \
    ((((r) * 31 / 255 >> 12) & 0x1f) | ((u16)((((b) * 31 / 255 >> 12) & 0x1f) << 10) | (((g) * 31 / 255 >> 12) & 0x1f) << 5))

void func_ov017_0225ed9c(void) {
    int r = 0x93000;
    int g = 0x98000;
    int b = 0xd3000;

    data_ov017_02260508 = (gSinCosTable[(data_ov017_02260700 >> 4) * 2] * 0x3e >> 12) + 0xed;
    data_ov017_02260700 += 0xc0;
    data_ov017_02260508 <<= 12;
    func_ov017_0225ef90(&r, &g, &b, data_ov017_02260508, 0x4da, 0xd3d);
    data_ov017_02260700 %= 0xffff;
    BG_PALETTE[0] = RGB(r, g, b);
    DB_BG_PALETTE[0] = RGB(r, g, b);
}
