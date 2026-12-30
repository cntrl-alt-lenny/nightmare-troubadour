#include "../game/angle_tables.h"
#include "../game/ov015_shared.h"

typedef long long s64;
extern int Fx_Divide(int numerator, int denominator);

void func_ov015_02276234(void) {
    Ov015Work *work = &data_ov015_0227f108;
    int time;
    int duration;
    int *x;
    int *y;
    int angle;

    if (data_ov015_02280108.unk4B8 == 0) {
        return;
    }
    time = work->unk14B4;
    duration = work->unk14B8;
    x = &work->unk1458;
    y = &work->unk145C;
    angle = Fx_Divide(time, duration) * 0x8000 >> 12;
    work->unk1458 = work->unk1460 + (work->unk1468 >> 1)
        - (int)(((s64)(work->unk1468 >> 1) * gSinCosTable[(angle >> 4) * 2 + 1] + 0x800) >> 12);
    angle = Fx_Divide(time, duration) * 0x8000 >> 12;
    work->unk145C = work->unk1464 + (work->unk146C >> 1)
        - (int)(((s64)(work->unk146C >> 1) * gSinCosTable[(angle >> 4) * 2 + 1] + 0x800) >> 12);
    time += 0x2000;
    if (time > duration) {
        *x = work->unk1460 + work->unk1468;
        *y = work->unk1464 + work->unk146C;
        time = 0;
        duration = 0;
    }
    work->unk14B4 = time;
    work->unk14B8 = duration;
}
