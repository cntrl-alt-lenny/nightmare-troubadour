typedef unsigned char u8;
typedef long long s64;

typedef struct {
    u8 pad0[0x450];
    int unk450;
    int unk454;
    int unk458;
    int unk45C;
    int unk460;
    int unk464;
    int unk468;
    int unk46C;
    u8 pad470[0x48];
    int unk4B8;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern int FX_Sqrt(int x);
extern int Fx_Divide(int numerator, int denominator);

void func_ov015_02261680(void) {
    int dy = data_ov015_0226b4a8.unk454 - data_ov015_0226b4a8.unk45C;
    int dx = data_ov015_0226b4a8.unk450 - data_ov015_0226b4a8.unk458;
    int dist = FX_Sqrt((int)(((s64)dx * dx + 0x800) >> 12) + (int)(((s64)dy * dy + 0x800) >> 12));
    int x = data_ov015_0226b4a8.unk458;
    int y = data_ov015_0226b4a8.unk45C;

    dx = data_ov015_0226b4a8.unk450 - x;
    dy = data_ov015_0226b4a8.unk454 - y;
    data_ov015_0226b4a8.unk460 = x;
    data_ov015_0226b4a8.unk464 = y;
    data_ov015_0226b4a8.unk468 = dx;
    data_ov015_0226b4a8.unk46C = dy;
    data_ov015_0226b4a8.unk4B8 = Fx_Divide(dist, 0x1000);
}
