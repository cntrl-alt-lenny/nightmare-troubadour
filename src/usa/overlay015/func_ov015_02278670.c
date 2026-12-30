#include "../game/ov000_shared.h"

typedef long long s64;
extern int FX_Sqrt(int x);
extern int Fx_Divide(int numerator, int denominator);

void func_ov015_02278670(void) {
    int dy = data_ov015_02282348.unk454 - data_ov015_02282348.unk45C;
    int dx = data_ov015_02282348.unk450 - data_ov015_02282348.unk458;
    int dist = FX_Sqrt((int)(((s64)dx * dx + 0x800) >> 12) + (int)(((s64)dy * dy + 0x800) >> 12));
    int x = data_ov015_02282348.unk458;
    int y = data_ov015_02282348.unk45C;

    dx = data_ov015_02282348.unk450 - x;
    dy = data_ov015_02282348.unk454 - y;
    data_ov015_02282348.unk460 = x;
    data_ov015_02282348.unk464 = y;
    data_ov015_02282348.unk468 = dx;
    data_ov015_02282348.unk46C = dy;
    data_ov015_02282348.unk4B8 = Fx_Divide(dist, 0x1000);
}
