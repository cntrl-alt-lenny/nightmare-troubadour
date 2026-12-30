#include "nitro/vec.h"
#include "../game/ov015_shared.h"

typedef long long s64;

extern Ov015State data_ov015_02282348;
extern int Fx_Divide(int numerator, int denominator);
/* The compiler's own float multiply and float to int helpers (_fmul, _ffix);
   called by name because the symbol table has no other name for them. */
extern float func_0205ec18(float a, float b);
extern int func_0205eb54(float x);

void func_ov015_0227b8e8(int x, int y, int width, int height, Vec3 *out, int noMargin) {
    Ov015_022697c4 *area = &data_ov015_02280670[data_ov015_02282348.unk494_0];
    Ov015VecF *max = &area->unk18;
    int marginX = 0x5000;
    int marginZ = 0x3c00;
    int minX = func_0205eb54(func_0205ec18(4096.0f, area->unk0.x));
    int minZ = func_0205eb54(func_0205ec18(4096.0f, area->unk0.z));
    int ratio;
    int size;

    if (noMargin) {
        marginX = marginZ = 0;
    }
    ratio = Fx_Divide(x, width);
    size = func_0205eb54(func_0205ec18(4096.0f, max->x)) - minX + marginX * 2;
    out->x = minX + (int)(((s64)size * ratio + 0x800) >> 12) - marginX;
    out->y = 0;
    ratio = Fx_Divide(y, height);
    size = func_0205eb54(func_0205ec18(4096.0f, max->z)) - minZ + marginZ * 2;
    out->z = minZ + (int)(((s64)size * ratio + 0x800) >> 12) - marginZ;
}
